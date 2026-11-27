#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/auth.h"
#include "../include/event.h"
#include "../include/feedback.h"
#include "../include/registration.h"

/*
 * Application entry-point module:
 * Displays menu screens, validates menu input, routes authenticated users
 * to role-specific dashboards, and controls the main program loop.
 */

/* Display the choices available before a user signs in. */
void showAuthenticationMenu()
{
    /* Authentication choices are shown before role-specific access is granted. */
    printf("\n=================================\n");
    printf("      EVENT MANAGEMENT SYSTEM\n");
    printf("=================================\n");

    printf("1. Login\n");
    printf("2. Create New Account\n");
    printf("3. Exit\n");

    printf("\nEnter your choice: ");
}


/* Display the menu and operations available to administrators. */
void showAdminMenu()
{
    printf("\n=================================\n");
    printf("       ADMIN DASHBOARD\n");
    printf("=================================\n");

    printf("1. Add New Event\n");
    printf("2. View All Events\n");
    printf("3. Search Event\n");
    printf("4. Update Event\n");
    printf("5. Delete Event\n");
    printf("6. View All Feedback\n");
    printf("7. View Feedback By Event\n");
    printf("8. Calculate Average Rating\n");
    printf("9. View All Registrations\n");
    printf("10. Search Registration\n");
    printf("11. Cancel Registration\n");
    printf("12. Logout\n");

    printf("\nEnter your choice: ");
}

/* Display the menu and operations available to normal users. */
void showUserMenu()
{
    printf("\n=================================\n");
    printf("        USER DASHBOARD\n");
    printf("=================================\n");

    printf("1. View All Events\n");
    printf("2. Search Event\n");
    printf("3. Register For Event\n");
    printf("4. Cancel Own Registration\n");
    printf("5. Submit Feedback\n");
    printf("6. Logout\n");

    printf("\nEnter your choice: ");
}

/* Run the administrator dashboard until the user logs out. */
void adminDashboard()
{
    int choice=0;
    int id;
    int ch;
    double average;

    /* Stay in the administrator interface until logout option 12 is selected. */
    do
    {
        showAdminMenu();

        /* Reject non-numeric menu input and keep the input stream synchronized. */
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
            /* Event management operations are available only from this admin dashboard. */
            case 1:
                createEvent();
                break;

            case 2:
                viewAllEvents();
                break;

            case 3:
                printf("Enter Event ID to search: ");

                /* Event IDs must be positive integers before any lookup is attempted. */
                if (scanf("%d", &id) == 1 && id > 0)
                    searchEventById(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 4:
                printf("Enter Event ID to update: ");

                /* Consume the remainder of the ID line before collecting event fields. */
                if (scanf("%d", &id) == 1 && id > 0)
                {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    updateEvent(id);
                }
                else
                {
                    printf("Invalid Event ID!\n");
                    while ((ch = getchar()) != '\n' && ch != EOF);
                }
                break;

            case 5:
                printf("Enter Event ID to delete: ");

                /* A valid positive ID is required for the delete operation. */
                if (scanf("%d", &id) == 1 && id > 0)
                    deleteEvent(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            /* Feedback and reporting operations. */
            case 6:
                viewAllFeedback();
                break;

            case 7:
                printf("Enter Event ID: ");

                /* Filter feedback only for a positive event identifier. */
                if (scanf("%d", &id) == 1 && id > 0)
                    viewFeedbackByEvent(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 8:
                printf("Enter Event ID: ");

                /* Negative averages indicate missing feedback, not an invalid input. */
                if (scanf("%d", &id) == 1 && id > 0)
                {
                    average = calculateAverageRating(id);

                    if (average >= 0)
                        printf("Average Rating: %.2f / 5\n", average);
                    else
                        printf("No feedback available for this event.\n");
                }
                else
                {
                    printf("Invalid Event ID!\n");
                }

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            /* Registration management operations. */
            case 9:
                viewAllRegistrations();
                break;

            case 10:
                printf("Enter Registration ID to search: ");

                /* Registration lookups require a positive registration identifier. */
                if (scanf("%d", &id) == 1 && id > 0)
                    searchRegistrationById(id);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 11:
                printf("Enter Registration ID to cancel: ");

                /* Administrator cancellation does not require an ownership check. */
                if (scanf("%d", &id) == 1 && id > 0)
                    cancelRegistration(id);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 12:
                /* The choice is used by the do-while condition to exit this dashboard. */
                printf("\nLogging out...\n");
                break;

            /* Recoverable menu error: redisplay the dashboard after reporting it. */
            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 12);
}

/* Run the user dashboard until the user logs out. */
void userDashboard(int userId)
{
    int choice = 0;
    int id;
    int ch;

    /* The user ID remains in scope so registrations and cancellation stay scoped. */
    do
    {
        showUserMenu();

        /* Reject non-numeric choices and discard the rejected input line. */
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
            /* Event browsing operations are read-only for normal users. */
            case 1:
                viewAllEvents();
                break;

            case 2:
                printf("Enter Event ID to search: ");

                /* Only positive event IDs are sent to the search function. */
                if (scanf("%d", &id) == 1 && id > 0)
                    searchEventById(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            /* Registration operations are restricted to the logged-in user. */
            case 3:
                /* Pass the authenticated user ID when creating a registration. */
                registerForEvent(userId);
                break;

            case 4:
                printf("Enter Registration ID to cancel: ");

                /* Ownership is enforced by cancelRegistrationForUser. */
                if (scanf("%d", &id) == 1 && id > 0)
                    cancelRegistrationForUser(id, userId);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 5:
                /* Feedback submission also verifies that the target event exists. */
                submitFeedback();
                break;

            case 6:
                /* The choice is used by the do-while condition to exit this dashboard. */
                printf("\nLogging out...\n");
                break;

            /* Invalid choices return to the same user menu after a message. */
            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 6);
}





int main()
{
    User loggedInUser;
    int choice=0;
    int ch;

    /*
     * Authentication initialization creates the user storage file and, when
     * necessary, prompts for creation of the initial administrator account.
     */
    if (!initializeAuthSystem())
    {
        printf("\nAuthentication system initialization failed.\n");
        return 1;
    }

    do
    {
        showAuthenticationMenu();

        /* Convert and validate the authentication menu selection. */
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
            case 1:
                /* Login success returns the complete account record for role routing. */
                if (loginUser(&loggedInUser))
                {
                    /* Administrator accounts receive event and feedback management access. */
                    if (strcmp(loggedInUser.role, "admin") == 0)
                    {
                        adminDashboard();
                    }
                    else if (strcmp(loggedInUser.role, "user") == 0)
                    {
                        /* Normal users pass their ID to registration and ownership checks. */
                        userDashboard(loggedInUser.userId);
                    }
                    else
                    {
                        printf("\nInvalid account role.\n");
                    }
                }
                break;

            case 2:
                /* Account creation never auto-selects or opens a role dashboard. */
                registerUser();
                break;

            case 3:
                /* Exit choice is handled here and by the surrounding loop condition. */
                printf("\nThank you for using Event Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}