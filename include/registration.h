
#ifndef REGISTRATION_H
#define REGISTRATION_H

#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 20

typedef struct {
    int registrationId;
    int eventId;
    int userId;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
} Registration;

// Registration functions
void registerForEvent(int userId);
void viewAllRegistrations(void);
void searchRegistrationById(int id);
void cancelRegistration(int id);
void cancelRegistrationForUser(int id, int userId);

#endif
