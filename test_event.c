#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "include/event.h"

static int readEventId(const char *prompt, int *id)
{
    char input[100];
    char *end;
    long value;

    printf("%s", prompt);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    value = strtol(input, &end, 10);

    if (end == input || value < 1 || value > INT_MAX)
    {
        printf("Invalid Event ID.\n");
        return 0;
    }

    while (*end == ' ' || *end == '\t')
        end++;

    if (*end != '\n' && *end != '\0')
    {
        printf("Invalid Event ID.\n");
        return 0;
    }

    *id = (int)value;
    return 1;
}

int main(void)
{
    int searchId;
    int updateId;
    int deleteId;

    printf("\n========================================\n");
    printf("       EVENT MANAGEMENT SYSTEM          \n");
    printf("          COMPLETE CRUD TEST            \n");
    printf("========================================\n");

    /* 1. CREATE */
    printf("\n========== 1. CREATE EVENT ==========\n");
    createEvent();

    /* 2. READ */
    printf("\n========== 2. READ ALL EVENTS ==========\n");
    viewAllEvents();

    /* SEARCH */
    printf("\n========== SEARCH EVENT BY ID ==========\n");

    if (!readEventId("Enter Event ID to search: ", &searchId))
        return 1;

    searchEventById(searchId);

    /* 3. UPDATE */
    printf("\n========== 3. UPDATE EVENT ==========\n");

    if (!readEventId("Enter Event ID to update: ", &updateId))
        return 1;

    updateEvent(updateId);

    printf("\n========== EVENTS AFTER UPDATE ==========\n");
    viewAllEvents();

    /* 4. DELETE */
    printf("\n========== 4. DELETE EVENT ==========\n");

    if (!readEventId("Enter Event ID to delete: ", &deleteId))
        return 1;

    deleteEvent(deleteId);

    printf("\n========== EVENTS AFTER DELETION ==========\n");
    viewAllEvents();

    printf("\n========================================\n");
    printf("          CRUD TEST COMPLETED            \n");
    printf("========================================\n");

    return 0;
}