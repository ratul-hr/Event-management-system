#include <stdio.h>
#include "include/event.h"

int main(void)
{
    int id;

    printf("\n===== EVENT MANAGEMENT TEST =====\n");

    /* Display all events */
    viewAllEvents();

    /* Update an event */
    printf("\nEnter Event ID to update: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        return 1;
    }

    /* Clear the remaining newline */
    while (getchar() != '\n')
        ;

    updateEvent(id);

    /* Display updated records */
    printf("\n===== UPDATED EVENT LIST =====\n");

    viewAllEvents();

    return 0;
}