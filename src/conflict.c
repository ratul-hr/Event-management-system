#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "../include/conflict.h"

#define EVENTS_FILE "data/events.txt"

/* Compare venue names while ignoring letter case and surrounding spaces. */
static int isSameVenue(const char *venue1, const char *venue2)
{
    /* Skip leading spaces. */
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

    /* Ignore trailing spaces. */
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


int checkSchedulingConflict(const Event *newEvent, int excludeEventId)
{
    FILE *file;
    char line[1000];
    Event existingEvent;

    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        return -1;
    }

    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line,
                   "%d|%99[^|]|%299[^|]|%10[^|]|%10[^|]|%5[^|]|%5[^|]|%99[^\n]",
                   &existingEvent.id,
                   existingEvent.title,
                   existingEvent.description,
                   existingEvent.startDate,
                   existingEvent.endDate,
                   existingEvent.startTime,
                   existingEvent.endTime,
                   existingEvent.venue) == 8)
        {
            /* Ignore the event currently being updated. */
            if (existingEvent.id == excludeEventId)
                continue;

            /* Check whether both events use the same venue. */
            if (isSameVenue(newEvent->venue, existingEvent.venue))
            {
                /* Check whether their schedules overlap. */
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


