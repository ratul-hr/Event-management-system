#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include "../include/conflict.h"

/*
 * Scheduling conflict module:
 * Detects overlapping events that use the same venue.
 *
 * It is used during event creation and update operations. A conflict is
 * reported with 1, no conflict with 0, and file/storage errors with -1.
 */

#define EVENTS_FILE "data/events.csv"
#define CSV_FIELD_COUNT 9
#define CSV_FIELD_SIZE 300

/* Parse a CSV line while supporting quoted fields and escaped quotes. */
static int parseCsvFields(const char *line,
                          char fields[][CSV_FIELD_SIZE],
                          int maxFields)
{
    int field = 0;
    int position = 0;
    int inQuotes = 0;
    int quoteClosed = 0;

    for (int i = 0; ; i++)
    {
        char ch = line[i];

        if (inQuotes)
        {
            if (ch == '\0')
                return 0;

            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    if (position >= CSV_FIELD_SIZE - 1)
                        return 0;

                    fields[field][position++] = '"';
                    i++;
                }
                else
                {
                    inQuotes = 0;
                    quoteClosed = 1;
                }
            }
            else
            {
                if (position >= CSV_FIELD_SIZE - 1)
                    return 0;

                fields[field][position++] = ch;
            }
        }
        else if (ch == ',' || ch == '\0' || ch == '\n' || ch == '\r')
        {
            fields[field][position] = '\0';

            if (ch == '\0' || ch == '\n' || ch == '\r')
                return field + 1;

            if (field + 1 >= maxFields)
                return 0;

            field++;
            position = 0;
            quoteClosed = 0;
        }
        else if (ch == '"')
        {
            if (position != 0 || quoteClosed)
                return 0;

            inQuotes = 1;
        }
        else
        {
            if (quoteClosed || position >= CSV_FIELD_SIZE - 1)
                return 0;

            fields[field][position++] = ch;
        }
    }
}

/* Copy a parsed CSV field into an event structure safely. */
static int copyCsvField(char *destination,
                        size_t destinationSize,
                        const char *source)
{
    size_t length = strlen(source);

    if (length >= destinationSize)
        return 0;

    strcpy(destination, source);
    return 1;
}

/* Convert a CSV record into an Event structure. */
static int parseEventCsvLine(const char *line, Event *event)
{
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE];
    char *endPointer;
    long value;

    if (line == NULL || event == NULL)
        return 0;

    if (parseCsvFields(line, fields, CSV_FIELD_COUNT) != CSV_FIELD_COUNT)
        return 0;

    /* Validate the event ID. */
    errno = 0;
    value = strtol(fields[0], &endPointer, 10);

    if (errno == ERANGE || endPointer == fields[0] ||
        *endPointer != '\0' || value <= 0 || value > INT_MAX)
        return 0;

    event->id = (int)value;

    /* Copy event details safely. */
    if (!copyCsvField(event->title, sizeof(event->title), fields[1]) ||
        !copyCsvField(event->description, sizeof(event->description), fields[2]) ||
        !copyCsvField(event->startDate, sizeof(event->startDate), fields[3]) ||
        !copyCsvField(event->endDate, sizeof(event->endDate), fields[4]) ||
        !copyCsvField(event->startTime, sizeof(event->startTime), fields[5]) ||
        !copyCsvField(event->endTime, sizeof(event->endTime), fields[6]) ||
        !copyCsvField(event->venue, sizeof(event->venue), fields[7]))
        return 0;

    /* Validate capacity so the complete CSV record is checked. */
    errno = 0;
    value = strtol(fields[8], &endPointer, 10);

    if (errno == ERANGE || endPointer == fields[8] ||
        *endPointer != '\0' || value <= 0 || value > INT_MAX)
        return 0;

    event->capacity = (int)value;

    return 1;
}

/* Compare venue names while ignoring letter case and surrounding spaces. */
static int isSameVenue(const char *venue1, const char *venue2)
{
    while (isspace((unsigned char)*venue1))
        venue1++;

    while (isspace((unsigned char)*venue2))
        venue2++;

    while (*venue1 && *venue2)
    {
        if (tolower((unsigned char)*venue1) !=
            tolower((unsigned char)*venue2))
        {
            return 0;
        }

        venue1++;
        venue2++;
    }

    while (isspace((unsigned char)*venue1))
        venue1++;

    while (isspace((unsigned char)*venue2))
        venue2++;

    return *venue1 == '\0' && *venue2 == '\0';
}

/* Compare two date-time combinations. */
static int compareDateTime(const char *date1, const char *time1,
                           const char *date2, const char *time2)
{
    int result = strcmp(date1, date2);

    if (result == 0)
        result = strcmp(time1, time2);

    return result;
}

/* Check whether two event schedules overlap. */
static int isScheduleOverlapping(const Event *event1,
                                 const Event *event2)
{
    int firstCondition;
    int secondCondition;

    firstCondition = compareDateTime(
        event1->startDate, event1->startTime,
        event2->endDate, event2->endTime);

    secondCondition = compareDateTime(
        event2->startDate, event2->startTime,
        event1->endDate, event1->endTime);

    return firstCondition < 0 && secondCondition < 0;
}

/*
 * Scan all saved events and determine whether the candidate schedule conflicts
 * with a different event at the same venue.
 */
int checkSchedulingConflict(const Event *newEvent, int excludeEventId)
{
    FILE *file;
    char line[1200];
    Event existingEvent;

    if (newEvent == NULL)
        return -1;

    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
        return -1;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (parseEventCsvLine(line, &existingEvent))
        {
            /* Exclude the event itself during updates. */
            if (existingEvent.id == excludeEventId)
                continue;

            /* Check whether both events use the same venue. */
            if (isSameVenue(newEvent->venue, existingEvent.venue))
            {
                if (isScheduleOverlapping(newEvent, &existingEvent))
                {
                    fclose(file);
                    return 1;
                }
            }
        }
    }

    if (ferror(file))
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    return 0;
}