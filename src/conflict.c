#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "../include/conflict.h"

/*
 * Scheduling conflict module:
 * Detects overlapping events that use the same venue.
 *
 * It is used during event creation and update operations.  A conflict is
 * reported with 1, no conflict with 0, and file/storage errors with -1.
 */

#define EVENTS_FILE "data/events.txt"

/* Compare venue names while ignoring letter case and surrounding spaces. */
static int isSameVenue(const char *venue1, const char *venue2)
{
    /* Skip leading whitespace so venue names are not distinguished by indentation. */
    while (isspace((unsigned char)*venue1))
        venue1++;

    while (isspace((unsigned char)*venue2))
        venue2++;

    while (*venue1 && *venue2)
    {
        /* Compare the two characters in lowercase for case-insensitive matching. */
        if (tolower((unsigned char)*venue1) !=
            tolower((unsigned char)*venue2))
        {
            return 0;
        }

        venue1++;
        venue2++;
    }

    /* Ignore trailing whitespace before deciding whether both strings ended. */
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
    /*
     * Dates and times are stored in fixed-width sortable formats:
     * YYYY-MM-DD and HH:MM.  Lexicographic comparison therefore follows
     * chronological order.
     */
    int result = strcmp(date1, date2);

    /* Compare time only when both events begin or end on the same date. */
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

    /* This condition checks whether event1 starts before event2 ends. */
    firstCondition = compareDateTime(
        event1->startDate, event1->startTime,
        event2->endDate, event2->endTime);

    /* This condition checks whether event2 starts before event1 ends. */
    secondCondition = compareDateTime(
        event2->startDate, event2->startTime,
        event1->endDate, event1->endTime);

    /*
     * Both conditions must be true for intervals to overlap.  Strict
     * comparisons allow adjacent events that meet at the end/start boundary.
     */
    return firstCondition < 0 && secondCondition < 0;
}


/*
 * Scan all saved events and determine whether the candidate schedule conflicts
 * with a different event at the same venue.
 */
int checkSchedulingConflict(const Event *newEvent, int excludeEventId)
{
    FILE *file;
    char line[1000];
    Event existingEvent;

    /* An absent event file is reported separately from a valid no-conflict result. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        return -1;
    }

    while (fgets(line, sizeof(line), file))
    {
        /* Parse only complete records with all eight event fields present. */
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
            /* Exclude the event itself during updates so it cannot conflict with itself. */
            if (existingEvent.id == excludeEventId)
                continue;

            /* Scheduling conflicts apply only when both events use the same venue. */
            if (isSameVenue(newEvent->venue, existingEvent.venue))
            {
                /* A matching venue and overlapping interval constitutes a conflict. */
                if (isScheduleOverlapping(newEvent, &existingEvent))
                {
                    fclose(file);
                    return 1;
                }
            }
        }
    }

    /* Distinguish a read error from a successfully checked conflict-free file. */
    if (ferror(file))
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    return 0;
}


