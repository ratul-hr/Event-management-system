#include <stdio.h>
#include <string.h>
#include "../include/auth.h"

int main()
{
    User loggedInUser;

    printf("\n========== AUTHENTICATION TEST ==========\n");

    /* Initialize authentication system. */
    if (!initializeAuthSystem())
    {
        printf("\nAuthentication initialization failed.\n");
        return 1;
    }

    /* Test normal user registration. */
    printf("\n--- NORMAL USER REGISTRATION TEST ---\n");

    if (!registerUser())
    {
        printf("\nUser registration failed.\n");
        return 1;
    }

    /* Test administrator login. */
    printf("\n--- ADMIN LOGIN TEST ---\n");

    if (!loginUser(&loggedInUser))
    {
        printf("\nAdmin login test failed.\n");
        return 1;
    }

    if (strcmp(loggedInUser.role, "admin") != 0)
    {
        printf("\nIncorrect administrator role.\n");
        return 1;
    }

    /* Test normal user login. */
    printf("\n--- NORMAL USER LOGIN TEST ---\n");

    if (!loginUser(&loggedInUser))
    {
        printf("\nNormal user login test failed.\n");
        return 1;
    }

    if (strcmp(loggedInUser.role, "user") != 0)
    {
        printf("\nIncorrect user role.\n");
        return 1;
    }

    printf("\n========== ALL TESTS PASSED ==========\n");

    return 0;
}
