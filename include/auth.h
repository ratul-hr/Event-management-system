#ifndef AUTH_H
#define AUTH_H

#define USERNAME_LENGTH 50
#define PASSWORD_LENGTH 160
#define ROLE_LENGTH 10

typedef struct
{
    int userId;
    char username[USERNAME_LENGTH];
    char passwordHash[PASSWORD_LENGTH];
    char role[ROLE_LENGTH];
} User;

/* Authenticate a user using their username and password. */
int loginUser(User *loggedInUser);

/* Register a new normal user. */
int registerUser();

/* Initialize the authentication system. */
int initializeAuthSystem();

#endif