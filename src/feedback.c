#include "../include/event.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/feedback.h"

#define FEEDBACK_FILE "data/feedback.txt"
/* Read and validate user input. */
static int readInput(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
        return 0;

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Input is too long. Try again.\n");
        return 0;
    }

    if (buffer[0] == '\0')
    {
        printf("Input cannot be empty.\n");
        return 0;
    }

    if (strchr(buffer, '|') != NULL)
    {
        printf("The character '|' is not allowed.\n");
        return 0;
    }

    return 1;
}

/* Generate a unique feedback ID. */
static int generateFeedbackId(void)
{
    FILE *file;
    char line[500];
    int id;
    int maxId = 100;

    file = fopen(FEEDBACK_FILE, "r");

    if (file == NULL)
        return 101;

    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|", &id) == 1 && id > maxId)
            maxId = id;
    }

    fclose(file);

    return maxId + 1;
}



int submitFeedback(void)
{
    Feedback feedback;
    FILE *file;

    printf("\n========== SUBMIT FEEDBACK ==========\n");

    /* Get the event ID. */
    printf("Enter Event ID: ");

    if (scanf("%d", &feedback.eventId) != 1)
    {
        printf("\nInvalid Event ID.\n");

        while (getchar() != '\n');
        return 0;
    }

    while (getchar() != '\n');

    if (feedback.eventId <= 0)
    {
        printf("\nEvent ID must be positive.\n");
        return 0;
    }

    /* Verify that the event exists. */
    printf("\nChecking event...\n");

    if (!searchEventById(feedback.eventId))
    {
        printf("\nFeedback cannot be submitted. Event not found.\n");
        return 0;
    }

    /* Get rating. */
    printf("\nEnter Rating (1-5): ");

    if (scanf("%d", &feedback.rating) != 1)
    {
        printf("\nInvalid rating.\n");

        while (getchar() != '\n');
        return 0;
    }

    while (getchar() != '\n');

    if (feedback.rating < 1 || feedback.rating > 5)
    {
        printf("\nRating must be between 1 and 5.\n");
        return 0;
    }

    /* Get written comment. */
    if (!readInput("Enter Your Feedback: ",
                   feedback.comment,
                   sizeof(feedback.comment)))
    {
        return 0;
    }

    /* Generate feedback ID. */
    feedback.feedbackId = generateFeedbackId();

    /* Open feedback file. */
    file = fopen(FEEDBACK_FILE, "a");

    if (file == NULL)
    {
        printf("\nError opening feedback file.\n");
        return 0;
    }

    /* Save feedback. */
    if (fprintf(file, "%d|%d|%d|%s\n",
                feedback.feedbackId,
                feedback.eventId,
                feedback.rating,
                feedback.comment) < 0)
    {
        printf("\nError saving feedback.\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    printf("\nFeedback submitted successfully!\n");
    printf("Feedback ID: %d\n", feedback.feedbackId);

    return 1;
}




void viewAllFeedback(void)
{
    Feedback feedback;
    FILE *file;
    char line[500];
    int count = 0;

    printf("\n========== ALL FEEDBACK ==========\n");

    file = fopen(FEEDBACK_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo feedback records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|%d|%d|%299[^\n]",
                   &feedback.feedbackId,
                   &feedback.eventId,
                   &feedback.rating,
                   feedback.comment) == 4)
        {
            printf("\nFeedback ID: %d\n", feedback.feedbackId);
            printf("Event ID:    %d\n", feedback.eventId);
            printf("Rating:      %d/5\n", feedback.rating);
            printf("Comment:     %s\n", feedback.comment);
            printf("----------------------------------\n");

            count++;
        }
    }

    fclose(file);

    if (count == 0)
    {
        printf("\nNo feedback records available.\n");
    }
    else
    {
        printf("\nTotal Feedback Records: %d\n", count);
    }
}




void viewFeedbackByEvent(int eventId)
{
    Feedback feedback;
    FILE *file;
    char line[500];
    int count = 0;

    printf("\n========== EVENT FEEDBACK ==========\n");
    printf("Event ID: %d\n", eventId);

    file = fopen(FEEDBACK_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo feedback records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|%d|%d|%299[^\n]",
                   &feedback.feedbackId,
                   &feedback.eventId,
                   &feedback.rating,
                   feedback.comment) == 4)
        {
            if (feedback.eventId == eventId)
            {
                printf("\nFeedback ID: %d\n", feedback.feedbackId);
                printf("Rating:      %d/5\n", feedback.rating);
                printf("Comment:     %s\n", feedback.comment);
                printf("----------------------------------\n");

                count++;
            }
        }
    }

    fclose(file);

    if (count == 0)
    {
        printf("\nNo feedback available for this event.\n");
    }
    else
    {
        printf("\nTotal Feedback for Event %d: %d\n",
               eventId, count);
    }
}




double calculateAverageRating(int eventId)
{
    Feedback feedback;
    FILE *file;
    char line[500];

    int totalRating = 0;
    int count = 0;

    file = fopen(FEEDBACK_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo feedback records found.\n");
        return -1.0;
    }

    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|%d|%d|%299[^\n]",
                   &feedback.feedbackId,
                   &feedback.eventId,
                   &feedback.rating,
                   feedback.comment) == 4)
        {
            if (feedback.eventId == eventId)
            {
                totalRating += feedback.rating;
                count++;
            }
        }
    }

    fclose(file);

    if (count == 0)
    {
        return -1.0;
    }

    return (double)totalRating / count;
}
