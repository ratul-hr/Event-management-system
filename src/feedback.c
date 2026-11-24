#include "../include/event.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/feedback.h"

/*
 * Feedback module:
 * Stores feedback for existing events in a pipe-delimited text file.
 * Supports submission, viewing, event filtering, and rating averages.
 */

/* Pipe-delimited feedback storage file. */
#define FEEDBACK_FILE "data/feedback.txt"

/*
 * Read one line of text safely and reject empty values or
 * the pipe character used as a field separator.
 */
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
        /* Convert fgets's newline terminator into a null terminator. */
        buffer[length - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        /* Discard the remainder of an overlong input line. */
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

/*
 * Generate the next feedback ID by finding the largest ID already
 * stored in the feedback file.
 */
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



/*
 * Collect a rating and comment for an existing event,
 * then append the feedback record to the storage file.
 */
int submitFeedback(void)
{
    Feedback feedback;
    FILE *file;

    printf("\n========== SUBMIT FEEDBACK ==========\n");

    /* Read and validate the event ID before requesting more feedback data. */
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

    /* A feedback record is allowed only for an existing event. */
    printf("\nChecking event...\n");

    if (!searchEventById(feedback.eventId))
    {
        printf("\nFeedback cannot be submitted. Event not found.\n");
        return 0;
    }

    /* Read a numeric rating within the supported 1-to-5 scale. */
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

    /* Read the optional text comment while enforcing safe input limits. */
    if (!readInput("Enter Your Feedback: ",
                   feedback.comment,
                   sizeof(feedback.comment)))
    {
        return 0;
    }

    /* Allocate an ID immediately before appending the new record. */
    feedback.feedbackId = generateFeedbackId();

    /* Append mode preserves all previously submitted feedback records. */
    file = fopen(FEEDBACK_FILE, "a");

    if (file == NULL)
    {
        printf("\nError opening feedback file.\n");
        return 0;
    }

    /* Store fields in the format: feedbackId|eventId|rating|comment. */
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




/* Display every valid feedback record in file order. */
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

    /* Parse each record and print only records with all fields present. */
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




/*
 * Display feedback for one event ID and report the number of matches.
 * The event ID itself is passed in by the feedback test menu.
 */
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

    /* Scan feedback records and print those associated with eventId. */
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




/*
 * Calculate the arithmetic mean rating for an event.
 * Returns -1.0 when the feedback file is unavailable or no ratings exist.
 */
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

    /* Accumulate ratings only for feedback belonging to eventId. */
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
