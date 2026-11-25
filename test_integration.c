#include <stdio.h>
#include "include/event.h"

int main(void)
{
    int id;

    printf("\n========== EVENT INTEGRATION TEST ==========\n");

    printf("\nTesting Create Event with Conflict Detection\n");
    createEvent();

    printf("\nTesting Update Event with Conflict Detection\n");
printf("Enter the Event ID you want to update: ");

if (scanf("%d", &id) != 1)
{
    printf("\nInvalid Event ID.\n");
    return 1;
}

/* Clear the leftover newline from the input buffer. */
int ch;
while ((ch = getchar()) != '\n' && ch != EOF)
{
    /* Discard remaining characters. */
}

updateEvent(id);

    return 0;
}
