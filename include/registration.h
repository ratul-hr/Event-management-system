
#ifndef REGISTRATION_H
#define REGISTRATION_H

/*
 * Maximum character counts include space for the null terminator.
 * These limits keep participant fields within their pipe-delimited records.
 */
#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 20

/*
  * Represents one participant registration stored in registrations.csv.
 * Each record links an event and a user with participant contact details.
 */
typedef struct {
    int registrationId;             /* Unique registration record identifier. */
    int eventId;                    /* ID of the event being attended. */
    int userId;                      /* ID of the account that created it. */
    char name[NAME_LENGTH];          /* Participant's display name. */
    char email[EMAIL_LENGTH];        /* Participant's email address. */
    char phone[PHONE_LENGTH];        /* Participant's phone number. */
} Registration;

/*
 * Prompt for and save a registration for the authenticated user.
 * userId is attached to the record for later ownership checks.
 */
void registerForEvent(int userId);

/* Display every valid registration record in storage order. */
void viewAllRegistrations(void);
void viewMyRegistrations(int userId);

/* Search for and display the registration that matches id. */
void searchRegistrationById(int id);

/* Cancel a registration by ID for administrator use. */
void cancelRegistration(int id);

/*
 * Cancel a registration only when it belongs to userId.
 * The operation reports denied ownership or a missing record through the UI.
 */
void cancelRegistrationForUser(int id, int userId);

#endif
