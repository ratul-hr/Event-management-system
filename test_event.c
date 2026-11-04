#include <stdio.h>
#include "include/event.h"

int main(void)
{
    int id;

    printf("\n===== EVENT MANAGEMENT TEST =====\n");
    
    viewAllEvents();
    printf("\nEnter Event ID to search: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        return 1;
    }
    searchEventById(id);
    return 0;
}