/*
 * Interactive test driver for the feedback module.
 * It provides menu-based access to feedback submission,
 * viewing, filtering, and average rating operations.
 */
#include <stdio.h>
#include "include/feedback.h"

int main(void)
{
<<<<<<< HEAD
    int eventId; // variable name must need to follow KISS method. study variable naming convention e.g. PasCal, snake_case, camelCase
    double average;
=======
    int eventId;    /* Event ID entered for feedback queries. */
    double average; /* Calculated average rating for an event. */
>>>>>>> bddb7c8250c769580c5a538ffaf9784222f2fe3f

    int choice;     /* Selected feedback test menu option. */

    /* Continue displaying the menu until Exit is selected. */
    do
    {
<<<<<<< HEAD
        // must need to add code_block. add proper comment.
=======
        /* Display the available feedback test operations. */
>>>>>>> bddb7c8250c769580c5a538ffaf9784222f2fe3f
        printf("\n========== FEEDBACK TEST MENU ==========\n");
        printf("1. Submit Feedback\n");
        printf("2. View All Feedback\n");
        printf("3. View Feedback by Event ID\n");
        printf("4. Calculate Average Rating\n");
        printf("5. Exit\n");
        // apply proper DRY method. DRY= Dont Repeat Yourself.

        printf("\nEnter your choice: ");

        /*
         * Validate the menu choice. If input is not an integer,
         * clear the remaining input line and repeat the menu.
         */
        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input.\n");
<<<<<<< HEAD
// add commenting
            int ch;
=======

            int ch; /* Character used to discard invalid input. */
>>>>>>> bddb7c8250c769580c5a538ffaf9784222f2fe3f
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        /* Dispatch the selected operation to the feedback module. */
        switch (choice)
        {
            case 1:
                /* Prompt for feedback details and submit it. */
                submitFeedback();
                break;

            case 2:
                /* Display every feedback record in the system. */
                viewAllFeedback();
                break;

            case 3:
                /* Read an event ID and show feedback linked to that event. */
                printf("Enter Event ID: ");

                if (scanf("%d", &eventId) == 1)
                    viewFeedbackByEvent(eventId);
                else
                    printf("Invalid Event ID.\n");

                break;

                //commenting //
            case 4:
                /* Read an event ID and calculate its average feedback rating. */
                printf("Enter Event ID: ");

                if (scanf("%d", &eventId) == 1)
                {
                    average = calculateAverageRating(eventId);

                    /* A negative result indicates that no feedback was found. */
                    if (average < 0)
                        printf("\nNo feedback available.\n");
                    else
                        printf("\nAverage Rating: %.2f/5\n", average);
                }
                else
                {
                    printf("Invalid Event ID.\n");
                }

                break;

            case 5:
                /* Exit the feedback test menu loop. */
                printf("\nExiting Feedback Module Test.\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
