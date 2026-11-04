#include <stdio.h>
#include "include/event.h"

int main(void)
{
    int id;

    printf("\n===== EVENT MANAGEMENT TEST =====\n");

    /* Display all events before deletion. */
    printf("\nBEFORE DELETION:\n");
    viewAllEvents();

    /* Ask for the event ID. */
    printf("\nEnter Event ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        return 1;
    }

    /* Clear input buffer. */
    while (getchar() != '\n' && !feof(stdin))
        ;

    /* Delete the selected event. */
    deleteEvent(id);

    /* Display remaining events. */
    printf("\nAFTER DELETION:\n");
    viewAllEvents();

    return 0;
}