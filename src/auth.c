#include <conio.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <bcrypt.h>
#include "../include/auth.h"

/*
 * Authentication module:
 * Stores users and securely hashes passwords with PBKDF2-HMAC-SHA256.
 */

#define USERS_FILE "data/users.csv"
#define SALT_LENGTH 16
#define HASH_LENGTH 32
#define PBKDF2_ITERATIONS 600000
#define CSV_FIELD_COUNT 4
#define CSV_FIELD_SIZE PASSWORD_LENGTH

/* Parse one CSV line into four fields. */
static int parseCsvFields(const char *line,
                          char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE])
{
    int field = 0;
    int index = 0;
    int quoted;

    if (line == NULL)
        return 0;

    while (field < CSV_FIELD_COUNT)
    {
        index = 0;
        quoted = 0;

        if (*line == '"')
        {
            quoted = 1;
            line++;
        }

        while (*line != '\0')
        {
            if (quoted)
            {
                if (*line == '"')
                {
                    if (*(line + 1) == '"')
                    {
                        if (index >= CSV_FIELD_SIZE - 1)
                            return 0;

                        fields[field][index++] = '"';
                        line += 2;
                    }
                    else
                    {
                        line++;
                        quoted = 0;
                        break;
                    }
                }
                else
                {
                    if (index >= CSV_FIELD_SIZE - 1)
                        return 0;

                    fields[field][index++] = *line++;
                }
            }
            else
            {
                if (*line == ',')
                    break;

                if (*line == '\r' || *line == '\n')
                    break;

                if (*line == '"')
                    return 0;

                if (index >= CSV_FIELD_SIZE - 1)
                    return 0;

                fields[field][index++] = *line++;
            }
        }

        if (quoted)
            return 0;

        fields[field][index] = '\0';

        if (field < CSV_FIELD_COUNT - 1)
        {
            if (*line != ',')
                return 0;

            line++;
        }
        else
        {
            if (*line != '\0' && *line != '\r' && *line != '\n')
                return 0;
        }

        field++;
    }

    return 1;
}

/* Convert a CSV line into a User structure. */
static int parseUserCsvLine(const char *line, User *user)
{
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE];
    char *end;
    long id;

    if (user == NULL || !parseCsvFields(line, fields))
        return 0;

    id = strtol(fields[0], &end, 10);

    if (fields[0][0] == '\0' || *end != '\0' ||
        id <= 0 || id > INT_MAX)
        return 0;

    if (strlen(fields[1]) >= sizeof(user->username) ||
        strlen(fields[2]) >= sizeof(user->passwordHash) ||
        strlen(fields[3]) >= sizeof(user->role))
        return 0;

    user->userId = (int)id;

    strcpy(user->username, fields[1]);
    strcpy(user->passwordHash, fields[2]);
    strcpy(user->role, fields[3]);

    return 1;
}

/* Write one CSV field, escaping commas and quotation marks. */
static void writeCsvField(FILE *file, const char *value)
{
    int needsQuotes = 0;

    for (const char *p = value; *p != '\0'; p++)
    {
        if (*p == ',' || *p == '"' || *p == '\n' || *p == '\r')
        {
            needsQuotes = 1;
            break;
        }
    }

    if (needsQuotes)
        fputc('"', file);

    for (const char *p = value; *p != '\0'; p++)
    {
        if (*p == '"')
            fputc('"', file);

        fputc(*p, file);
    }

    if (needsQuotes)
        fputc('"', file);
}

/* Write a complete user record in CSV format. */
static int writeUserCsvRecord(FILE *file, const User *user)
{
    if (file == NULL || user == NULL)
        return 0;

    fprintf(file, "%d,", user->userId);
    writeCsvField(file, user->username);
    fputc(',', file);
    writeCsvField(file, user->passwordHash);
    fputc(',', file);
    writeCsvField(file, user->role);
    fputc('\n', file);

    return !ferror(file);
}





/* Create the CSV file header if the file is empty. */
static int ensureUsersCsvHeader(void)
{
    FILE *file = fopen(USERS_FILE, "a+");

    if (file == NULL)
        return 0;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    if (ftell(file) == 0)
    {
        if (fprintf(file, "userId,username,passwordHash,role\n") < 0)
        {
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}





/*
 * Passwords are never stored directly.  The login and registration
 * modules store a PBKDF2 encoded value in the users data file.
 */

/* Read a password without displaying its characters. */
static int readPasswordInput(
    const char *prompt,
    char *password,
    size_t size)
{
    size_t length = 0;
    size_t overflow = 0;
    int character;

    if (password == NULL || size == 0)
        return 0;

    /* Echo an asterisk instead of each typed character for privacy. */
    printf("%s", prompt);

    while ((character = _getch()) != '\r')
    {
        /* Backspace removes the most recently entered character. */
        if (character == '\b')
        {
            if (overflow > 0)
            {
                overflow--;
                printf("\b \b");
            }
            else if (length > 0)
            {
                length--;
                printf("\b \b");
            }
        }
        else if (character == 0 || character == 224)
        {
            /* Consume extended-key sequences such as arrow keys. */
            _getch();
        }
        else if (character >= 32 && character <= 126)
        {
            /* Store printable ASCII only and retain an overflow count. */
            if (length < size - 1)
            {
                password[length++] = (char)character;
            }
            else
            {
                overflow++;
            }

            printf("*");
        }
    }

    password[length] = '\0';
    printf("\n");

    /* Overflow is rejected so a password cannot hide trailing text. */
    if (overflow > 0)
    {
        password[0] = '\0';
        printf("\nError: Password exceeds the maximum allowed length.\n");
        return 0;
    }

    return length > 0;
}




/* Validate a username before registration. */
static int isValidUsername(const char *username)
{
    size_t length = strlen(username);

    /* Enforce the configured minimum and maximum username lengths. */
    if (length < 3 || length >= USERNAME_LENGTH)
    {
        return 0;
    }

    for (size_t i = 0; i < length; i++)
    {
        /* Pipe is a storage delimiter and whitespace makes login ambiguous. */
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

    /* Password length is the current strength requirement. */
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
    if (!ensureUsersCsvHeader())
    {
        printf("\nError: Unable to initialize users.csv!\n");
        return 0;
    }

    /* The application requires at least one administrator account. */
    int adminStatus = adminExists();

    if (adminStatus == -1)
    {
        printf("\nError: Unable to check administrator records.\n");
        return 0;
    }

    if (adminStatus == 0)
    {
        if (!createAdminAccount())
        {
            return 0;
        }
    }

    return 1;
}



/* Check whether a username already exists. */
int usernameExists(const char *username)
{
    FILE *file = fopen(USERS_FILE, "r");
    User user;
    char line[512];

    if (file == NULL)
        return -1;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strcmp(line, "userId,username,passwordHash,role\n") == 0 ||
            strcmp(line, "userId,username,passwordHash,role\r\n") == 0)
        {
            continue;
        }

        if (!parseUserCsvLine(line, &user))
        {
            fclose(file);
            return -1;
        }

        if (strcmp(user.username, username) == 0)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}




/* Check whether an administrator account exists. */
int adminExists()
{
    FILE *file = fopen(USERS_FILE, "r");
    User user;
    char line[512];

    if (file == NULL)
        return -1;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strcmp(line, "userId,username,passwordHash,role\n") == 0 ||
            strcmp(line, "userId,username,passwordHash,role\r\n") == 0)
        {
            continue;
        }

        if (!parseUserCsvLine(line, &user))
        {
            fclose(file);
            return -1;
        }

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

    if (file == NULL)
        return -1;

    char line[512];
    User user;
    int maxId = 100;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strcmp(line, "userId,username,passwordHash,role\n") == 0 ||
            strcmp(line, "userId,username,passwordHash,role\r\n") == 0)
        {
            continue;
        }

        if (!parseUserCsvLine(line, &user))
        {
            fclose(file);
            return -1;
        }

        if (user.userId > maxId)
            maxId = user.userId;
    }

    fclose(file);

    if (maxId == INT_MAX)
        return -1;

    return maxId + 1;
}




/* Generate a cryptographically secure random salt. */
static int generateSalt(unsigned char *salt)
{
    /* BCrypt supplies OS-backed cryptographic randomness for each password. */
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

    /* Open the HMAC-SHA256 provider before deriving the PBKDF2 key. */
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

    /* Provider resources must be released even after a derivation failure. */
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

    /* Encode each salt and hash byte as two hexadecimal characters. */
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
    /* Hex-encoded values must contain exactly twice as many characters as bytes. */
    if (strlen(input) != outputLength * 2)
    {
        return 0;
    }

    for (size_t i = 0; i < outputLength; i++)
    {
        unsigned char high;
        unsigned char low;

        char first = input[i * 2];
        char second = input[i * 2 + 1];

        /* Accept both uppercase and lowercase hexadecimal digits. */
        if (first >= '0' && first <= '9')
            high = first - '0';
        else if (first >= 'a' && first <= 'f')
            high = first - 'a' + 10;
        else if (first >= 'A' && first <= 'F')
            high = first - 'A' + 10;
        else
            return 0;

        if (second >= '0' && second <= '9')
            low = second - '0';
        else if (second >= 'a' && second <= 'f')
            low = second - 'a' + 10;
        else if (second >= 'A' && second <= 'F')
            low = second - 'A' + 10;
        else
            return 0;

        output[i] = (unsigned char)((high << 4) | low);
    }

    return 1;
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

    /* A unique random salt prevents identical passwords sharing a digest. */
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

    /* Store algorithm, iteration count, salt, and digest in one field. */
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

    /* Fully parse the encoded format and require exactly one trailing field. */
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

    /* Reject unsupported algorithms and unsafe iteration counts. */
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

    /* Malformed hexadecimal fields must never reach the comparison step. */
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
    /* Registration data is kept only in memory until validation succeeds. */
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    char encodedHash[PASSWORD_LENGTH];

    printf("\n========== USER REGISTRATION ==========\n");

    printf("Enter username: ");

/* Read one line and detect input that overflowed the username buffer. */
if (fgets(username, sizeof(username), stdin) == NULL)
{
    return 0;
}

if (strchr(username, '\n') == NULL)
{
    int nextCharacter = getchar();

    if (nextCharacter != '\n' && nextCharacter != EOF)
    {
        while ((nextCharacter = getchar()) != '\n' &&
               nextCharacter != EOF)
        {
            /* Discard excess input. */
        }

        printf("\nError: Username is too long.\n");
        return 0;
    }
}

username[strcspn(username, "\n")] = '\0';

    /* All username rules are applied before checking database uniqueness. */
    if (!isValidUsername(username))
    {
        printf("\nError: Username must contain 3-49 characters "
               "without spaces.\n");
        return 0;
    }

int usernameStatus = usernameExists(username);

    /* Storage lookup failure is different from an available username. */
    if (usernameStatus == -1)
    {
        printf("\nError: Unable to access the user database.\n");
        return 0;
    }

    if (usernameStatus == 1)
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

    /* Appending creates the normal user record without replacing existing users. */
    if (file == NULL)
    {
        printf("\nError: Unable to save user information.\n");
        return 0;
    }

    int newUserId = generateUserId();

    /* Do not write a partial registration if ID allocation failed. */
    if (newUserId == -1)
    {
        fclose(file);
        printf("\nError: Unable to generate a user ID.\n");
        return 0;
    }

    User newUser;

    newUser.userId = newUserId;

    strcpy(newUser.username, username);
    strcpy(newUser.passwordHash, encodedHash);
    strcpy(newUser.role, "user");

    int writeSuccess = writeUserCsvRecord(file, &newUser);

    /* Treat either the write or close operation as part of persistence success. */
    if (fclose(file) != 0)
    {
        writeSuccess = 0;
    }

    if (!writeSuccess)
    {
        printf("\nError: Unable to save user information.\n");
        return 0;
    }

    printf("\nRegistration successful!\n");
    printf("You can now log in using your credentials.\n");

    return 1;
}




/* Create the first administrator account. */
static int createAdminAccount(void)
{
    /* Use separate setup data because the first account is an administrator. */
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    char encodedHash[PASSWORD_LENGTH];

    printf("\n========== INITIAL ADMIN SETUP ==========\n");
    printf("No administrator account exists.\n");
    printf("Create your administrator account.\n\n");

    printf("Enter admin username: ");

    /* Read and validate the administrator username like a normal username. */
    if (fgets(username, sizeof(username), stdin) == NULL)
    {
        return 0;
    }

    if (strchr(username, '\n') == NULL)
    {
        int character;

        while ((character = getchar()) != '\n' && character != EOF)
        {
            /* Discard excess input. */
        }

        printf("\nError: Username is too long.\n");
        return 0;
    }

    username[strcspn(username, "\n")] = '\0';

    if (!isValidUsername(username))
    {
        printf("\nError: Username must contain 3-49 characters "
               "without spaces.\n");
        return 0;
    }

    int usernameStatus = usernameExists(username);

    /* This setup cannot continue if the user file cannot be inspected. */
    if (usernameStatus == -1)
    {
        printf("\nError: Unable to access the user database.\n");
        return 0;
    }
    if (usernameStatus == 1)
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

    /* Administrator setup is not complete until the role is persisted. */
    if (file == NULL)
    {
        printf("\nError: Unable to save administrator information.\n");
        return 0;
    }

    int newUserId = generateUserId();

    if (newUserId == -1)
    {
        fclose(file);
        printf("\nError: Unable to generate a user ID.\n");
        return 0;
    }

    User newAdmin;

    newAdmin.userId = newUserId;

    strcpy(newAdmin.username, username);
    strcpy(newAdmin.passwordHash, encodedHash);
    strcpy(newAdmin.role, "admin");

    int writeSuccess = writeUserCsvRecord(file, &newAdmin);

    if (fclose(file) != 0)
    {
        writeSuccess = 0;
    }

    if (!writeSuccess)
    {
        printf("\nError: Unable to save administrator information.\n");
        return 0;
    }

    printf("\nAdministrator account created successfully!\n");

    return 1;
}




/* Authenticate a user using their username and password. */
int loginUser(User *loggedInUser)
{
    /* Validate the caller before collecting credentials. */
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];

    if (loggedInUser == NULL)
    {
        return 0;
    }

    printf("\n========== USER LOGIN ==========\n");

    printf("Enter username: ");

/* Read one line and reject usernames longer than the input buffer. */
if (fgets(username, sizeof(username), stdin) == NULL)
{
    return 0;
}

if (strchr(username, '\n') == NULL)
{
    int nextCharacter = getchar();

    if (nextCharacter != '\n' && nextCharacter != EOF)
    {
        while ((nextCharacter = getchar()) != '\n' &&
               nextCharacter != EOF)
        {
            /* Discard excess input. */
        }

        printf("\nError: Username is too long.\n");
        return 0;
    }
}

username[strcspn(username, "\n")] = '\0';

    /* Login does not permit an empty username. */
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

    /* Authentication cannot succeed if the user database is unavailable. */
    if (file == NULL)
    {
        printf("\nError: Unable to access user records.\n");
        return 0;
    }

    User user;
    int authenticated = 0;
    char line[512];

    /* Read and parse CSV records until the matching account is found. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strcmp(line, "userId,username,passwordHash,role\n") == 0 ||
            strcmp(line, "userId,username,passwordHash,role\r\n") == 0)
        {
            continue;
        }

        if (!parseUserCsvLine(line, &user))
        {
            printf("\nError: Invalid user record in database.\n");
            fclose(file);
            return 0;
        }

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




