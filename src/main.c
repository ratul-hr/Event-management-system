
#include <stdio.h>
#include <stdlib.h>

#include "../include/event.h"
#include "../include/feedback.h"
#include "../include/registration.h"

int main() {
    int choice;
    int id;
    int ch;
    double average;

    do {
        printf("\n=================================\n");
        printf("      EVENT MANAGEMENT SYSTEM\n");
        printf("=================================\n");

        printf("1. Add New Event\n");
printf("2. View All Events\n");
printf("3. Search Event\n");
printf("4. Update Event\n");
printf("5. Delete Event\n");
printf("6. Submit Feedback\n");
printf("7. View All Feedback\n");
printf("8. View Feedback By Event\n");
printf("9. Calculate Average Rating\n");

printf("10. Register For Event\n");
printf("11. View All Registrations\n");
printf("12. Search Registration\n");
printf("13. Cancel Registration\n");
printf("14. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice) {

            case 1:
                createEvent();
                break;

            case 2:
                viewAllEvents();
                break;

            case 3:
                printf("Enter Event ID to search: ");

                if (scanf("%d", &id) == 1 && id > 0) {
                    searchEventById(id);
                } else {
                    printf("Invalid Event ID!\n");
                }

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 4:
                printf("Enter Event ID to update: ");

                if (scanf("%d", &id) == 1 && id > 0) {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    updateEvent(id);
                } else {
                    printf("Invalid Event ID!\n");
                    while ((ch = getchar()) != '\n' && ch != EOF);
                }
                break;

            case 5:
                printf("Enter Event ID to delete: ");

                if (scanf("%d", &id) == 1 && id > 0) {
                    deleteEvent(id);
                } else {
                    printf("Invalid Event ID!\n");
                }

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 6:
                submitFeedback();
                break;

            case 7:
                viewAllFeedback();
                break;

            case 8:
                printf("Enter Event ID: ");

                if (scanf("%d", &id) == 1 && id > 0) {
                    viewFeedbackByEvent(id);
                } else {
                    printf("Invalid Event ID!\n");
                }

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 9:
                printf("Enter Event ID: ");

                if (scanf("%d", &id) == 1 && id > 0) {
                    average = calculateAverageRating(id);

                    if (average >= 0) {
                        printf("Average Rating: %.2f / 5\n", average);
                    } else {
                        printf("No feedback available for this event.\n");
                    }
                } else {
                    printf("Invalid Event ID!\n");
                }

                while ((ch = getchar()) != '\n' && ch != EOF);
                break;

            case 10:
    registerForEvent();
    break;

case 11:
    viewAllRegistrations();
    break;

case 12:
    printf("Enter Registration ID to search: ");

    if (scanf("%d", &id) == 1 && id > 0) {
        searchRegistrationById(id);
    } else {
        printf("Invalid Registration ID!\n");
    }

    while ((ch = getchar()) != '\n' && ch != EOF);
    break;

case 13:
    printf("Enter Registration ID to cancel: ");

    if (scanf("%d", &id) == 1 && id > 0) {
        cancelRegistration(id);
    } else {
        printf("Invalid Registration ID!\n");
    }

    while ((ch = getchar()) != '\n' && ch != EOF);
    break;

case 14:
    printf("Thank you for using Event Management System!\n");
    break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 14);

    return 0;
}
