#include <stdio.h>
#include <string.h>
#include "../include/auth.h"

/*
 * Manual authentication test:
 * Exercises storage initialization, account registration, login,
 * and role validation using terminal input.
 */
int main()
{
    /* Receives the ID, username, encoded password data, and role after login. */
    User loggedInUser;

    printf("\n========== AUTHENTICATION TEST ==========\n");

    /*
     * Initialization must create or open the user file and establish an
     * administrator account before registration and login tests begin.
     */
    if (!initializeAuthSystem())
    {
        printf("\nAuthentication initialization failed.\n");
        return 1;
    }

    /*
     * User registration test:
     * registerUser prompts for a username and password, validates uniqueness,
     * hashes the password, and appends a normal user account.
     */
    printf("\n--- NORMAL USER REGISTRATION TEST ---\n");

    if (!registerUser())
    {
        printf("\nUser registration failed.\n");
        return 1;
    }

    /*
     * Administrator login test:
     * loginUser prompts for credentials and copies the matching account into
     * loggedInUser. This test verifies that the returned account is actually
     * an administrator rather than checking only that login succeeded.
     */
    printf("\n--- ADMIN LOGIN TEST ---\n");

    if (!loginUser(&loggedInUser))
    {
        printf("\nAdmin login test failed.\n");
        return 1;
    }

    /* Role comparison protects downstream dashboards from incorrect account routing. */
    if (strcmp(loggedInUser.role, "admin") != 0)
    {
        printf("\nIncorrect administrator role.\n");
        return 1;
    }

    /*
     * Normal user login test:
     * Reuse the same login API with credentials for the registered user and
     * verify the role returned in the populated User structure.
     */
    printf("\n--- NORMAL USER LOGIN TEST ---\n");

    if (!loginUser(&loggedInUser))
    {
        printf("\nNormal user login test failed.\n");
        return 1;
    }

    /* Confirm role-based behavior by rejecting an account marked as anything else. */
    if (strcmp(loggedInUser.role, "user") != 0)
    {
        printf("\nIncorrect user role.\n");
        return 1;
    }

    /* This message is reached only when initialization and all assertions succeed. */
    printf("\n========== ALL TESTS PASSED ==========\n");

    return 0;
}
