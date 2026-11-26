/*
 * Test driver for the event management CRUD operations.
 * Each section prompts for an event ID and calls the matching
 * create, read, update, or delete function.
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "../include/event.h"

/*
 * Read a positive event ID from stdin and reject empty, nonnumeric,
 * out-of-range, or extra-character input.
 */
static int readEventId(const char *prompt, int *id)
{
    char input[100]; /* Raw input line read from stdin. */
    char *end;       /* Pointer used by strtol for unconverted input. */
    long value;      /* Intermediate value for range checking. */

    /* Display the caller's prompt and read one complete line. */
    printf("%s", prompt);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    /* Convert the numeric prefix to a long integer. */
    value = strtol(input, &end, 10);

    /* Require a positive ID that fits in both int and INT_MAX. */
    if (end == input || value < 1 || value > INT_MAX)
    {
        printf("Invalid Event ID.\n");
        return 0;
    }

    /* Allow trailing spaces or tabs after the numeric ID. */
    while (*end == ' ' || *end == '\t')
        end++;

    /* Reject letters or other unexpected characters after the ID. */
    if (*end != '\n' && *end != '\0')
    {
        printf("Invalid Event ID.\n");
        return 0;
    }

    /* Return a valid, range-checked ID through the output parameter. */
    *id = (int)value;
    return 1;
}

int main(void)
{
    int searchId;  /* Event ID used for the search operation. */
    int updateId;  /* Event ID used for the update operation. */
    int deleteId;  /* Event ID used for the delete operation. */

    /* Print the test application title and section banner. */
    printf("\n========================================\n");
    printf("       EVENT MANAGEMENT SYSTEM          \n");
    printf("          COMPLETE CRUD TEST            \n");
    printf("========================================\n");

    /* 1. CREATE: prompt for event details and add a new event. */
    printf("\n========== 1. CREATE EVENT ==========\n");
    createEvent();

    /* 2. READ: display all events after creation. */
    printf("\n========== 2. READ ALL EVENTS ==========\n");
    viewAllEvents();

    /* SEARCH: read and validate an ID, then find the matching event. */
    printf("\n========== SEARCH EVENT BY ID ==========\n");

    if (!readEventId("Enter Event ID to search: ", &searchId))
        return 1;

    searchEventById(searchId);

    /* 3. UPDATE: modify the event selected by the validated ID. */
    printf("\n========== 3. UPDATE EVENT ==========\n");

    if (!readEventId("Enter Event ID to update: ", &updateId))
        return 1;

    updateEvent(updateId);

    /* Confirm the update by listing the current event records. */
    printf("\n========== EVENTS AFTER UPDATE ==========\n");
    viewAllEvents();

    /* 4. DELETE: remove the event selected by the validated ID. */
    printf("\n========== 4. DELETE EVENT ==========\n");

    if (!readEventId("Enter Event ID to delete: ", &deleteId))
        return 1;

    deleteEvent(deleteId);

    /* Confirm the deletion by listing the remaining event records. */
    printf("\n========== EVENTS AFTER DELETION ==========\n");
    viewAllEvents();

    printf("\n========================================\n");
    printf("          CRUD TEST COMPLETED            \n");
    printf("========================================\n");

    return 0;
}