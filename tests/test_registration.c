#include <stdio.h>
#include "../include/registration.h"

int main()
{
    printf("\n========== REGISTRATION OWNERSHIP TEST ==========\n");

    /* Register an event for user ID 102. */
    printf("\n--- REGISTRATION TEST ---\n");
    registerForEvent(102);

    /* Display all registrations. */
    printf("\n--- VIEW REGISTRATIONS TEST ---\n");
    viewAllRegistrations();

    /* Test unauthorized cancellation. */
    printf("\n--- UNAUTHORIZED CANCELLATION TEST ---\n");
    cancelRegistrationForUser(1, 101);

    /* Test authorized cancellation. */
    printf("\n--- AUTHORIZED CANCELLATION TEST ---\n");
    cancelRegistrationForUser(1, 102);

    /* Confirm cancellation. */
    printf("\n--- FINAL REGISTRATION CHECK ---\n");
    viewAllRegistrations();

    return 0;
}
