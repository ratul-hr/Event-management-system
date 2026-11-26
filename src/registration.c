
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/registration.h"

#define USER_FILE "data/users.txt"
#define TEMP_FILE "data/users.tmp"

// Read a string safely
void readInput(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// Read a positive integer
int readPositiveInt(const char *message) {
    char input[50];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return -1;
        }

        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (end != input && *end == '\n' &&
            value > 0 && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Enter a positive number.\n");
    }
}

// Find the next registration ID
int getNextRegistrationId(void) {
    FILE *fp;
    Registration r;
    int maxId = 0;

    fp = fopen(USER_FILE, "r");

    if (fp == NULL) {
        return 1;
    }

    while (fscanf(fp, "%d|%d|%99[^|]|%99[^|]|%19[^\n]\n",
                  &r.registrationId,
                  &r.eventId,
                  r.name,
                  r.email,
                  r.phone) == 5) {

        if (r.registrationId > maxId) {
            maxId = r.registrationId;
        }
    }

    fclose(fp);
    return maxId + 1;
}

// Register a participant for an event
void registerForEvent(void) {
    FILE *fp;
    Registration r;

    printf("\n========== EVENT REGISTRATION ==========\n");

    r.registrationId = getNextRegistrationId();

    r.eventId = readPositiveInt("Enter Event ID: ");

    if (r.eventId == -1) {
        return;
    }

    printf("Enter Participant Name: ");
    readInput(r.name, NAME_LENGTH);

    if (strlen(r.name) == 0 || strchr(r.name, '|') != NULL) {
        printf("Invalid name!\n");
        return;
    }

    printf("Enter Email Address: ");
    readInput(r.email, EMAIL_LENGTH);

    if (strlen(r.email) == 0 || strchr(r.email, '|') != NULL ||
        strchr(r.email, '@') == NULL) {
        printf("Invalid email address!\n");
        return;
    }

    printf("Enter Phone Number: ");
    readInput(r.phone, PHONE_LENGTH);

    if (strlen(r.phone) == 0 || strchr(r.phone, '|') != NULL) {
        printf("Invalid phone number!\n");
        return;
    }

    fp = fopen(USER_FILE, "a");

    if (fp == NULL) {
        printf("Error opening users.txt!\n");
        return;
    }

    fprintf(fp, "%d|%d|%s|%s|%s\n",
            r.registrationId,
            r.eventId,
            r.name,
            r.email,
            r.phone);

    fclose(fp);

    printf("\nRegistration successful!\n");
    printf("Registration ID: %d\n", r.registrationId);
}

// View all registrations
void viewAllRegistrations(void) {
    FILE *fp;
    Registration r;
    int found = 0;

    fp = fopen(USER_FILE, "r");

    if (fp == NULL) {
        printf("\nNo registration records found.\n");
        return;
    }

    printf("\n============= ALL REGISTRATIONS =============\n");

    printf("%-10s %-10s %-20s %-25s %-15s\n",
           "Reg ID", "Event ID", "Name", "Email", "Phone");

    printf("--------------------------------------------------------------------------\n");

    while (fscanf(fp, "%d|%d|%99[^|]|%99[^|]|%19[^\n]\n",
                  &r.registrationId,
                  &r.eventId,
                  r.name,
                  r.email,
                  r.phone) == 5) {

        printf("%-10d %-10d %-20s %-25s %-15s\n",
               r.registrationId,
               r.eventId,
               r.name,
               r.email,
               r.phone);

        found = 1;
    }

    if (!found) {
        printf("No registrations available.\n");
    }

    fclose(fp);
}

// Search registration by ID
void searchRegistrationById(int id) {
    FILE *fp;
    Registration r;
    int found = 0;

    fp = fopen(USER_FILE, "r");

    if (fp == NULL) {
        printf("No registration records found.\n");
        return;
    }

    while (fscanf(fp, "%d|%d|%99[^|]|%99[^|]|%19[^\n]\n",
                  &r.registrationId,
                  &r.eventId,
                  r.name,
                  r.email,
                  r.phone) == 5) {

        if (r.registrationId == id) {

            printf("\n========== REGISTRATION DETAILS ==========\n");
            printf("Registration ID : %d\n", r.registrationId);
            printf("Event ID        : %d\n", r.eventId);
            printf("Participant     : %s\n", r.name);
            printf("Email           : %s\n", r.email);
            printf("Phone           : %s\n", r.phone);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nRegistration not found!\n");
    }

    fclose(fp);
}

// Cancel a registration
void cancelRegistration(int id) {
    FILE *fp, *temp;
    Registration r;
    int found = 0;

    fp = fopen(USER_FILE, "r");

    if (fp == NULL) {
        printf("No registration records found.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d|%d|%99[^|]|%99[^|]|%19[^\n]\n",
                  &r.registrationId,
                  &r.eventId,
                  r.name,
                  r.email,
                  r.phone) == 5) {

        if (r.registrationId == id) {
            found = 1;
        } else {
            fprintf(temp, "%d|%d|%s|%s|%s\n",
                    r.registrationId,
                    r.eventId,
                    r.name,
                    r.email,
                    r.phone);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove(USER_FILE) == 0 &&
            rename(TEMP_FILE, USER_FILE) == 0) {
            printf("\nRegistration cancelled successfully!\n");
        } else {
            printf("Error updating registration file!\n");
        }
    } else {
        remove(TEMP_FILE);
        printf("\nRegistration ID not found!\n");
    }
}
