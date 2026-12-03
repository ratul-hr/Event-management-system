#include <stdio.h>
#include <string.h>
#include "../include/conflict.h"

/*
 * Manual scheduling-conflict test:
 * Verifies that an event being updated is excluded from conflict detection.
 */
int main(void)
{
    Event testEvent;
    int result;

    /* Construct a complete candidate event matching an existing record ID. */
    testEvent.id = 105;
    strcpy(testEvent.title, "Update Test");
    strcpy(testEvent.description, "Testing event exclusion");
    strcpy(testEvent.startDate, "2026-11-20");
    strcpy(testEvent.endDate, "2026-11-20");
    strcpy(testEvent.startTime, "09:00");
    strcpy(testEvent.endTime, "17:00");
    strcpy(testEvent.venue, "China Hall");

    /* Exclude ID 105 so the test candidate does not conflict with itself. */
    printf("\n========== EXCLUSION TEST ==========\n");

    result = checkSchedulingConflict(&testEvent, 105);

    /* Translate the API return code into a readable test result. */
    if (result == 1)
        printf("CONFLICT DETECTED!\n");
    else if (result == 0)
        printf("NO CONFLICT DETECTED.\n");
    else
        printf("ERROR READING EVENT FILE.\n");

    /* Reproduce the DIU overlap: event 121 is 01:00-16:00 on this date. */
    testEvent.id = 122;
    strcpy(testEvent.title, "Conflict Regression Test");
    strcpy(testEvent.description, "Same venue and overlapping schedule");
    strcpy(testEvent.startDate, "2026-12-05");
    strcpy(testEvent.endDate, "2026-12-05");
    strcpy(testEvent.startTime, "01:00");
    strcpy(testEvent.endTime, "17:00");
    strcpy(testEvent.venue, "DIU");

    printf("\n========== SAVED VENUE CONFLICT TEST ==========\n");
    result = checkSchedulingConflict(&testEvent, -1);

    if (result != 1)
    {
        printf("FAILED: expected the saved DIU event to conflict.\n");
        return 1;
    }

    printf("PASSED: overlapping DIU event was detected.\n");
    return 0;
}

