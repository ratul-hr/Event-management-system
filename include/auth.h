#ifndef AUTH_H
#define AUTH_H

/*
 * Maximum storage sizes include space for the null terminator.
 * These limits keep authentication fields consistent with user data parsing.
 */
#define USERNAME_LENGTH 50
#define PASSWORD_LENGTH 160
#define ROLE_LENGTH 10

/*
 * Represents one user account stored in the authentication data file.
 * passwordHash contains an encoded PBKDF2 value, never the plaintext password.
 */
typedef struct
{
    int userId;                           /* Unique numeric account identifier. */
    char username[USERNAME_LENGTH];       /* Login name used to find the account. */
    char passwordHash[PASSWORD_LENGTH];   /* Encoded PBKDF2 password digest. */
    char role[ROLE_LENGTH];               /* Account role: "admin" or "user". */
} User;

/*
 * Authenticate a user and populate loggedInUser on success.
 * Returns 1 for a successful login and 0 for invalid credentials or errors.
 * loggedInUser must be a valid, non-NULL User pointer.
 */
int loginUser(User *loggedInUser);

/*
 * Prompt for and register a new account with the "user" role.
 * Returns 1 when the account is saved successfully and 0 otherwise.
 */
int registerUser(void);

/*
 * Prepare authentication storage and ensure an administrator account exists.
 * Call this once before login or registration operations.
 * Returns 1 on success and 0 if storage or administrator setup fails.
 */
int initializeAuthSystem(void);

#endif