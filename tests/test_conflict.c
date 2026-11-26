#include <stdio.h>
#include <string.h>
#include "../include/conflict.h"

int main(void)
{
    Event testEvent;
    int result;

    testEvent.id = 105;
    strcpy(testEvent.title, "Update Test");
    strcpy(testEvent.description, "Testing event exclusion");
    strcpy(testEvent.startDate, "2026-11-20");
    strcpy(testEvent.endDate, "2026-11-20");
    strcpy(testEvent.startTime, "09:00");
    strcpy(testEvent.endTime, "17:00");
    strcpy(testEvent.venue, "China Hall");

    printf("\n========== EXCLUSION TEST ==========\n");

    result = checkSchedulingConflict(&testEvent, 105);

    if (result == 1)
        printf("CONFLICT DETECTED!\n");
    else if (result == 0)
        printf("NO CONFLICT DETECTED.\n");
    else
        printf("ERROR READING EVENT FILE.\n");

    return 0;
}

