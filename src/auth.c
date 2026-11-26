#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <bcrypt.h>
#include "../include/auth.h"

#define USERS_FILE "data/users.txt"
#define SALT_LENGTH 16
#define HASH_LENGTH 32
#define PBKDF2_ITERATIONS 600000


/* Read a password without displaying its characters. */
static int readPasswordInput(
    const char *prompt,
    char *password,
    size_t size)
{
    size_t length = 0;
    int character;

    printf("%s", prompt);

    while ((character = _getch()) != '\r')
    {
        if (character == '\b')
        {
            if (length > 0)
            {
                length--;
                printf("\b \b");
            }
        }
        else if (character == 0 || character == 224)
        {
            /* Ignore special keys. */
            _getch();
        }
        else if (character >= 32 && character <= 126 &&
                 length < size - 1)
        {
            password[length++] = (char)character;
            printf("*");
        }
    }

    password[length] = '\0';
    printf("\n");

    return length > 0;
}




/* Validate a username before registration. */
static int isValidUsername(const char *username)
{
    size_t length = strlen(username);

    if (length < 3 || length >= USERNAME_LENGTH)
    {
        return 0;
    }

    for (size_t i = 0; i < length; i++)
    {
        if (username[i] == '|' ||
            username[i] == ' ' ||
            username[i] == '\t' ||
            username[i] == '\n')
        {
            return 0;
        }
    }

    return 1;
}




/* Validate password strength. */
static int isValidPassword(const char *password)
{
    size_t length = strlen(password);

    if (length < 8 || length >= PASSWORD_LENGTH)
    {
        return 0;
    }

    return 1;
}





static int adminExists(void);
static int createAdminAccount(void);

/* Initialize the authentication system. */
int initializeAuthSystem()
{
    FILE *file = fopen(USERS_FILE, "a");

    if (file == NULL)
    {
        printf("\nError: Unable to access user storage file.\n");
        return 0;
    }

    fclose(file);

    if (!adminExists())
    {
        if (!createAdminAccount())
        {
            return 0;
        }
    }

    return 1;
}



/* Check whether a username already exists. */
static int usernameExists(const char *username)
{
    FILE *file = fopen(USERS_FILE, "r");

    if (file == NULL)
    {
        return 0;
    }

    User user;

    while (fscanf(file, "%d|%49[^|]|%159[^|]|%9[^\n]",
                  &user.userId,
                  user.username,
                  user.passwordHash,
                  user.role) == 4)
    {
        if (strcmp(user.username, username) == 0)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}




/* Check whether an administrator account already exists. */
static int adminExists(void)
{
    FILE *file = fopen(USERS_FILE, "r");

    if (file == NULL)
    {
        return 0;
    }

    User user;

    while (fscanf(file, "%d|%49[^|]|%159[^|]|%9[^\n]",
                  &user.userId,
                  user.username,
                  user.passwordHash,
                  user.role) == 4)
    {
        if (strcmp(user.role, "admin") == 0)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}



/* Generate the next available user ID. */
static int generateUserId()
{
    FILE *file = fopen(USERS_FILE, "r");

    int maxId = 100;
    User user;

    if (file == NULL)
    {
        return maxId + 1;
    }

    while (fscanf(file, "%d|%49[^|]|%159[^|]|%9[^\n]",
                  &user.userId,
                  user.username,
                  user.passwordHash,
                  user.role) == 4)
    {
        if (user.userId > maxId)
        {
            maxId = user.userId;
        }
    }

    fclose(file);

    return maxId + 1;
}




/* Generate a cryptographically secure random salt. */
static int generateSalt(unsigned char *salt)
{
    NTSTATUS status = BCryptGenRandom(
        NULL,
        salt,
        SALT_LENGTH,
        BCRYPT_USE_SYSTEM_PREFERRED_RNG
    );

    return status == 0;
}



/* Derive a password hash using PBKDF2-HMAC-SHA256. */
static int hashPassword(
    const char *password,
    const unsigned char *salt,
    unsigned char *hash)
{
    BCRYPT_ALG_HANDLE algorithm = NULL;

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm,
        BCRYPT_SHA256_ALGORITHM,
        NULL,
        BCRYPT_ALG_HANDLE_HMAC_FLAG
    );

    if (status != 0)
    {
        return 0;
    }

    status = BCryptDeriveKeyPBKDF2(
        algorithm,
        (PUCHAR)password,
        (ULONG)strlen(password),
        (PUCHAR)salt,
        SALT_LENGTH,
        PBKDF2_ITERATIONS,
        hash,
        HASH_LENGTH,
        0
    );

    BCryptCloseAlgorithmProvider(algorithm, 0);

    return status == 0;
}



/* Convert binary data into a hexadecimal string. */
static void toHex(
    const unsigned char *input,
    size_t inputLength,
    char *output)
{
    static const char hexDigits[] = "0123456789abcdef";

    for (size_t i = 0; i < inputLength; i++)
    {
        output[i * 2] = hexDigits[input[i] >> 4];
        output[i * 2 + 1] = hexDigits[input[i] & 0x0F];
    }

    output[inputLength * 2] = '\0';
}





/* Convert a hexadecimal string into binary data. */
static int fromHex(
    const char *input,
    unsigned char *output,
    size_t outputLength)
{
    for (size_t i = 0; i < outputLength; i++)
    {
        unsigned int value;

        if (sscanf(input + (i * 2), "%2x", &value) != 1)
        {
            return 0;
        }

        output[i] = (unsigned char)value;
    }

    return input[outputLength * 2] == '\0';
}




/* Create the encoded password hash for storage. */
static int createPasswordHash(
    const char *password,
    char *encodedHash)
{
    unsigned char salt[SALT_LENGTH];
    unsigned char hash[HASH_LENGTH];

    char saltHex[SALT_LENGTH * 2 + 1];
    char hashHex[HASH_LENGTH * 2 + 1];

    if (!generateSalt(salt))
    {
        return 0;
    }

    if (!hashPassword(password, salt, hash))
    {
        return 0;
    }

    toHex(salt, SALT_LENGTH, saltHex);
    toHex(hash, HASH_LENGTH, hashHex);

    int written = snprintf(
        encodedHash,
        PASSWORD_LENGTH,
        "PBKDF2$%d$%s$%s",
        PBKDF2_ITERATIONS,
        saltHex,
        hashHex
    );

    return written > 0 && written < PASSWORD_LENGTH;
}




/* Verify a password against its stored PBKDF2 hash. */
static int verifyPassword(
    const char *password,
    const char *encodedHash)
{
    char format[20];
    unsigned long iterations;
    char saltHex[SALT_LENGTH * 2 + 1];
    char hashHex[HASH_LENGTH * 2 + 1];
    char extra;

    if (sscanf(
            encodedHash,
            "%19[^$]$%lu$%32[0-9a-fA-F]$%64[0-9a-fA-F]%c",
            format,
            &iterations,
            saltHex,
            hashHex,
            &extra) != 4)
    {
        return 0;
    }

    if (strcmp(format, "PBKDF2") != 0 ||
        iterations < 1 ||
        iterations > 2000000 ||
        strlen(saltHex) != SALT_LENGTH * 2 ||
        strlen(hashHex) != HASH_LENGTH * 2)
    {
        return 0;
    }

    unsigned char salt[SALT_LENGTH];
    unsigned char storedHash[HASH_LENGTH];
    unsigned char calculatedHash[HASH_LENGTH];

    if (!fromHex(saltHex, salt, SALT_LENGTH) ||
        !fromHex(hashHex, storedHash, HASH_LENGTH))
    {
        return 0;
    }

    /* Derive a hash using the stored iteration count. */
    BCRYPT_ALG_HANDLE algorithm = NULL;

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm,
        BCRYPT_SHA256_ALGORITHM,
        NULL,
        BCRYPT_ALG_HANDLE_HMAC_FLAG
    );

    if (status != 0)
    {
        return 0;
    }

    status = BCryptDeriveKeyPBKDF2(
        algorithm,
        (PUCHAR)password,
        (ULONG)strlen(password),
        salt,
        SALT_LENGTH,
        iterations,
        calculatedHash,
        HASH_LENGTH,
        0
    );

    BCryptCloseAlgorithmProvider(algorithm, 0);

    if (status != 0)
    {
        return 0;
    }

    /* Compare hashes without stopping at the first mismatch. */
    unsigned char difference = 0;

    for (size_t i = 0; i < HASH_LENGTH; i++)
    {
        difference |= storedHash[i] ^ calculatedHash[i];
    }

    return difference == 0;
}




/* Register a new normal user. */
int registerUser()
{
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    char encodedHash[PASSWORD_LENGTH];

    printf("\n========== USER REGISTRATION ==========\n");

    printf("Enter username: ");

    if (fgets(username, sizeof(username), stdin) == NULL)
    {
        return 0;
    }

    username[strcspn(username, "\n")] = '\0';

    if (!isValidUsername(username))
    {
        printf("\nError: Username must contain 3-49 characters "
               "without spaces.\n");
        return 0;
    }

    if (usernameExists(username))
    {
        printf("\nError: This username already exists.\n");
        return 0;
    }

    if (!readPasswordInput("Enter password: ", password, sizeof(password)))
    {
        printf("\nError: Password cannot be empty.\n");
        return 0;
    }

    if (!isValidPassword(password))
    {
        printf("\nError: Password must contain at least 8 characters.\n");
        return 0;
    }

    if (!createPasswordHash(password, encodedHash))
    {
        printf("\nError: Unable to secure the password.\n");
        return 0;
    }

    FILE *file = fopen(USERS_FILE, "a");

    if (file == NULL)
    {
        printf("\nError: Unable to save user information.\n");
        return 0;
    }

    fprintf(
        file,
        "%d|%s|%s|user\n",
        generateUserId(),
        username,
        encodedHash
    );

    fclose(file);

    printf("\nRegistration successful!\n");
    printf("You can now log in using your credentials.\n");

    return 1;
}




/* Create the first administrator account. */
static int createAdminAccount(void)
{
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    char encodedHash[PASSWORD_LENGTH];

    printf("\n========== INITIAL ADMIN SETUP ==========\n");
    printf("No administrator account exists.\n");
    printf("Create your administrator account.\n\n");

    printf("Enter admin username: ");

    if (fgets(username, sizeof(username), stdin) == NULL)
    {
        return 0;
    }

    username[strcspn(username, "\n")] = '\0';

    if (!isValidUsername(username))
    {
        printf("\nError: Username must contain 3-49 characters "
               "without spaces.\n");
        return 0;
    }

    if (usernameExists(username))
    {
        printf("\nError: This username already exists.\n");
        return 0;
    }

    if (!readPasswordInput("Enter admin password: ",
                           password, sizeof(password)))
    {
        printf("\nError: Password cannot be empty.\n");
        return 0;
    }

    if (!isValidPassword(password))
    {
        printf("\nError: Password must contain at least 8 characters.\n");
        return 0;
    }

    if (!createPasswordHash(password, encodedHash))
    {
        printf("\nError: Unable to secure the password.\n");
        return 0;
    }

    FILE *file = fopen(USERS_FILE, "a");

    if (file == NULL)
    {
        printf("\nError: Unable to save administrator information.\n");
        return 0;
    }

    fprintf(
        file,
        "%d|%s|%s|admin\n",
        generateUserId(),
        username,
        encodedHash
    );

    fclose(file);

    printf("\nAdministrator account created successfully!\n");

    return 1;
}




/* Authenticate a user using their username and password. */
int loginUser(User *loggedInUser)
{
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];

    if (loggedInUser == NULL)
    {
        return 0;
    }

    printf("\n========== USER LOGIN ==========\n");

    printf("Enter username: ");

    if (fgets(username, sizeof(username), stdin) == NULL)
    {
        return 0;
    }

    username[strcspn(username, "\n")] = '\0';

    if (strlen(username) == 0)
    {
        printf("\nError: Username cannot be empty.\n");
        return 0;
    }

    if (!readPasswordInput("Enter password: ",
                           password, sizeof(password)))
    {
        printf("\nError: Password cannot be empty.\n");
        return 0;
    }

    FILE *file = fopen(USERS_FILE, "r");

    if (file == NULL)
    {
        printf("\nError: Unable to access user records.\n");
        return 0;
    }

    User user;
    int authenticated = 0;

    while (fscanf(file, "%d|%49[^|]|%159[^|]|%9[^\n]",
                  &user.userId,
                  user.username,
                  user.passwordHash,
                  user.role) == 4)
    {
        if (strcmp(user.username, username) == 0)
        {
            if (verifyPassword(password, user.passwordHash))
            {
                *loggedInUser = user;
                authenticated = 1;
            }

            break;
        }
    }

    fclose(file);

    if (!authenticated)
    {
        printf("\nLogin failed: Invalid username or password.\n");
        return 0;
    }

    printf("\nLogin successful!\n");
    printf("Welcome, %s!\n", loggedInUser->username);
    printf("Account role: %s\n", loggedInUser->role);

    return 1;
}




