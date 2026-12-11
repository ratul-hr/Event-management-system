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

/* CSV feedback storage file. */
#define FEEDBACK_FILE "data/feedback.csv"
#define CSV_FIELD_COUNT 4
#define CSV_FIELD_SIZE COMMENT_LENGTH

/*
 * Parse a CSV line into fields.
 * Supports quoted fields, commas, and escaped quotation marks.
 */
static int parseCsvFields(const char *line,
                          char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE])
{
    int field = 0;
    int position = 0;
    int inQuotes = 0;
    int closedQuote = 0;
    int i = 0;

    if (line == NULL)
        return 0;

    memset(fields, 0,
           CSV_FIELD_COUNT * CSV_FIELD_SIZE * sizeof(char));

    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r')
    {
        char ch = line[i];

        if (inQuotes)
        {
            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    if (position >= CSV_FIELD_SIZE - 1)
                        return 0;

                    fields[field][position++] = '"';
                    i += 2;
                    continue;
                }

                inQuotes = 0;
                closedQuote = 1;
            }
            else
            {
                if (position >= CSV_FIELD_SIZE - 1)
                    return 0;

                fields[field][position++] = ch;
            }
        }
        else if (ch == ',' )
        {
            field++;
            position = 0;
            closedQuote = 0;

            if (field >= CSV_FIELD_COUNT)
                return 0;
        }
        else if (ch == '"' && position == 0 && !closedQuote)
        {
            inQuotes = 1;
        }
        else
        {
            if (closedQuote || ch == '"')
                return 0;

            if (position >= CSV_FIELD_SIZE - 1)
                return 0;

            fields[field][position++] = ch;
        }

        i++;
    }

    if (inQuotes || field != CSV_FIELD_COUNT - 1)
        return 0;

    return 1;
}

/* Convert a CSV record into a Feedback structure. */
static int parseFeedbackCsvLine(const char *line, Feedback *feedback)
{
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE];
    char *end;
    long value;

    if (feedback == NULL ||
        !parseCsvFields(line, fields))
        return 0;

    value = strtol(fields[0], &end, 10);
    if (fields[0][0] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
        return 0;

    feedback->feedbackId = (int)value;

    value = strtol(fields[1], &end, 10);
    if (fields[1][0] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
        return 0;

    feedback->eventId = (int)value;

    value = strtol(fields[2], &end, 10);
    if (fields[2][0] == '\0' || *end != '\0' ||
        value < 1 || value > 5)
        return 0;

    feedback->rating = (int)value;

    if (strlen(fields[3]) >= sizeof(feedback->comment))
        return 0;

    strcpy(feedback->comment, fields[3]);

    return 1;
}

/* Write one CSV field, escaping commas and quotation marks when needed. */
static int writeCsvField(FILE *file, const char *value)
{
    int needsQuotes = 0;

    for (const char *p = value; *p != '\0'; p++)
    {
        if (*p == ',' || *p == '"' || *p == '\n' || *p == '\r')
        {
            needsQuotes = 1;
            break;
        }
    }

    if (needsQuotes && fputc('"', file) == EOF)
        return 0;

    for (const char *p = value; *p != '\0'; p++)
    {
        if (*p == '"' && fputc('"', file) == EOF)
            return 0;

        if (fputc(*p, file) == EOF)
            return 0;
    }

    if (needsQuotes && fputc('"', file) == EOF)
        return 0;

    return 1;
}

/* Write a complete feedback record in CSV format. */
static int writeFeedbackCsvRecord(FILE *file, const Feedback *feedback)
{
    if (fprintf(file, "%d,%d,%d,",
                feedback->feedbackId,
                feedback->eventId,
                feedback->rating) < 0)
        return 0;

    if (!writeCsvField(file, feedback->comment))
        return 0;

    return fputc('\n', file) != EOF;
}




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
    Feedback feedback;
    int maxId = 100;

    file = fopen(FEEDBACK_FILE, "r");

    if (file == NULL)
        return 101;

    while (fgets(line, sizeof(line), file))
    {
        if (parseFeedbackCsvLine(line, &feedback) &&
            feedback.feedbackId > maxId)
        {
            maxId = feedback.feedbackId;
        }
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

    /* Store the feedback record in CSV format. */
    if (!writeFeedbackCsvRecord(file, &feedback))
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

        /* Parse each CSV record and display valid feedback entries. */
    while (fgets(line, sizeof(line), file))
    {
        if (parseFeedbackCsvLine(line, &feedback))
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

    /* Scan CSV records and print feedback associated with eventId. */
    while (fgets(line, sizeof(line), file))
    {
        if (parseFeedbackCsvLine(line, &feedback))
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

        /* Accumulate ratings from valid CSV records for the requested event. */
    while (fgets(line, sizeof(line), file))
    {
        if (parseFeedbackCsvLine(line, &feedback))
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
