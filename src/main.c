#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/auth.h"
#include "../include/event.h"
#include "../include/feedback.h"
#include "../include/registration.h"


void showAuthenticationMenu()
{
    printf("\n=================================\n");
    printf("      EVENT MANAGEMENT SYSTEM\n");
    printf("=================================\n");

    printf("1. Login\n");
    printf("2. Create New Account\n");
    printf("3. Exit\n");

    printf("\nEnter your choice: ");
}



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




void adminDashboard()
{
    int choice=0;
    int id;
    int ch;
    double average;

    do
    {
        showAdminMenu();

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
                createEvent();
                break;

            case 2:
                viewAllEvents();
                break;

            case 3:
                printf("Enter Event ID to search: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    searchEventById(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 4:
                printf("Enter Event ID to update: ");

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

                if (scanf("%d", &id) == 1 && id > 0)
                    deleteEvent(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 6:
                viewAllFeedback();
                break;

            case 7:
                printf("Enter Event ID: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    viewFeedbackByEvent(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 8:
                printf("Enter Event ID: ");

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

            case 9:
                viewAllRegistrations();
                break;

            case 10:
                printf("Enter Registration ID to search: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    searchRegistrationById(id);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 11:
                printf("Enter Registration ID to cancel: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    cancelRegistration(id);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 12:
                printf("\nLogging out...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 12);
}




void userDashboard(int userId)
{
    int choice = 0;
    int id;
    int ch;

    do
    {
        showUserMenu();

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
                viewAllEvents();
                break;

            case 2:
                printf("Enter Event ID to search: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    searchEventById(id);
                else
                    printf("Invalid Event ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 3:
                registerForEvent(userId);
                break;

            case 4:
                printf("Enter Registration ID to cancel: ");

                if (scanf("%d", &id) == 1 && id > 0)
                    cancelRegistrationForUser(id, userId);
                else
                    printf("Invalid Registration ID!\n");

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 5:
                submitFeedback();
                break;

            case 6:
                printf("\nLogging out...\n");
                break;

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

    /* Initialize the authentication system. */
    if (!initializeAuthSystem())
    {
        printf("\nAuthentication system initialization failed.\n");
        return 1;
    }

    do
    {
        showAuthenticationMenu();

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
                if (loginUser(&loggedInUser))
                {
                    if (strcmp(loggedInUser.role, "admin") == 0)
                    {
                        adminDashboard();
                    }
                    else if (strcmp(loggedInUser.role, "user") == 0)
                    {
                        userDashboard(loggedInUser.userId);
                    }
                    else
                    {
                        printf("\nInvalid account role.\n");
                    }
                }
                break;

            case 2:
                registerUser();
                break;

            case 3:
                printf("\nThank you for using Event Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}