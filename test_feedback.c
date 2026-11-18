#include <stdio.h>
#include "include/feedback.h"

int main(void)
{
    int eventId; // variable name must need to follow KISS method. study variable naming convention e.g. PasCal, snake_case, camelCase
    double average;

    int choice;

    do
    {
        // must need to add code_block. add proper comment.
        printf("\n========== FEEDBACK TEST MENU ==========\n");
        printf("1. Submit Feedback\n");
        printf("2. View All Feedback\n");
        printf("3. View Feedback by Event ID\n");
        printf("4. Calculate Average Rating\n");
        printf("5. Exit\n");
        // apply proper DRY method. DRY= Dont Repeat Yourself.

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input.\n");
// add commenting
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:
                submitFeedback();
                break;

            case 2:
                viewAllFeedback();
                break;

            case 3:
                printf("Enter Event ID: ");

                if (scanf("%d", &eventId) == 1)
                    viewFeedbackByEvent(eventId);
                else
                    printf("Invalid Event ID.\n");

                break;

                //commenting //
            case 4:
                printf("Enter Event ID: ");

                if (scanf("%d", &eventId) == 1)
                {
                    average = calculateAverageRating(eventId);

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
                printf("\nExiting Feedback Module Test.\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
