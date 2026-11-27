
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/registration.h"

#define REGISTRATIONS_FILE "data/registrations.txt"
#define TEMP_FILE "data/registrations.tmp"

/*
 * Registration module:
 * Stores event registrations and supports listing, searching,
 * cancelling, and ownership-restricted cancellation.
 *
 * Records use a pipe-delimited format:
 * registrationId|eventId|userId|name|email|phone
 */

/* Read a line safely and remove its newline terminator. */
void readInput(char *buffer, int size) {
    /* fgets reads at most size characters and preserves the newline on success. */
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

/* Prompt until a valid positive 32-bit integer is entered. */
int readPositiveInt(const char *message) {
    char input[50];
    char *end;
    long value;

    /* Keep asking after invalid input instead of returning an unsafe value. */
    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return -1;
        }

        /* strtol reports the position where numeric parsing stopped. */
        value = strtol(input, &end, 10);

        /* Permit harmless trailing spaces before the newline. */
        while (*end == ' ' || *end == '\t') {
            end++;
        }

        /* Accept only a complete positive line within the 32-bit ID range. */
        if (end != input && *end == '\n' &&
            value > 0 && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Enter a positive number.\n");
    }
}

/* Find the largest stored registration ID and return the next one. */
int getNextRegistrationId(void) {
    FILE *fp;
    Registration r;
    int maxId = 0;

    /* An absent file has no existing records, so numbering starts at one. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL) {
        return 1;
    }

while (fscanf(fp, "%d|%d|%d|%99[^|]|%99[^|]|%19[^\n]",
              &r.registrationId,
              &r.eventId,
              &r.userId,
              r.name,
              r.email,
              r.phone) == 6)
{
    /* Track the largest valid registration ID found in the storage file. */
    if (r.registrationId > maxId)
    {
        maxId = r.registrationId;
    }
}

    fclose(fp);
    return maxId + 1;
}

/* Collect participant details and append a new registration. */
void registerForEvent(int userId) {
    FILE *fp;
    Registration r;

    printf("\n========== EVENT REGISTRATION ==========\n");

    /* Allocate a new registration ID before collecting the remaining fields. */
    r.registrationId = getNextRegistrationId();

    /* The authenticated user ID is attached to the registration record. */
    r.userId = userId;

    /* Event IDs must be positive and within the supported integer range. */
    r.eventId = readPositiveInt("Enter Event ID: ");

    if (r.eventId == -1) {
        return;
    }

    printf("Enter Participant Name: ");
    readInput(r.name, NAME_LENGTH);

    /* Reject empty names and pipe characters used as field separators. */
    if (strlen(r.name) == 0 || strchr(r.name, '|') != NULL) {
        printf("Invalid name!\n");
        return;
    }

    printf("Enter Email Address: ");
    readInput(r.email, EMAIL_LENGTH);

    /* Basic email validation requires a nonempty value and an at sign. */
    if (strlen(r.email) == 0 || strchr(r.email, '|') != NULL ||
        strchr(r.email, '@') == NULL) {
        printf("Invalid email address!\n");
        return;
    }

    printf("Enter Phone Number: ");
    readInput(r.phone, PHONE_LENGTH);

    /* A phone value must be nonempty and cannot contain the delimiter. */
    if (strlen(r.phone) == 0 || strchr(r.phone, '|') != NULL) {
        printf("Invalid phone number!\n");
        return;
    }

    fp = fopen(REGISTRATIONS_FILE, "a");

    /* Append mode preserves all existing registration records. */
    if (fp == NULL) {
        printf("Error opening registrations.txt!\n");
        return;
    }

    fprintf(fp, "%d|%d|%d|%s|%s|%s\n",
        r.registrationId,
        r.eventId,
        r.userId,
        r.name,
        r.email,
        r.phone);

    /* Closing the file completes the persistent append operation. */
    fclose(fp);

    printf("\nRegistration successful!\n");
    printf("Registration ID: %d\n", r.registrationId);
}

/* Display all stored registration records. */
void viewAllRegistrations(void) {
    FILE *fp;
    Registration r;
    int found = 0;

    /* Reading an absent file means that no registrations exist yet. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL) {
        printf("\nNo registration records found.\n");
        return;
    }

    printf("\n============= ALL REGISTRATIONS =============\n");

    printf("%-10s %-10s %-10s %-20s %-25s %-15s\n",
       "Reg ID", "Event ID", "User ID","Name", "Email", "Phone");

    printf("--------------------------------------------------------------------------\n");

while (fscanf(fp, "%d|%d|%d|%99[^|]|%99[^|]|%19[^\n]",
              &r.registrationId,
              &r.eventId,
              &r.userId,
              r.name,
              r.email,
              r.phone) == 6)
{
    /* Print each complete, successfully parsed registration as a table row. */
    printf("%-10d %-10d %-10d %-20s %-25s %-15s\n",
           r.registrationId,
           r.eventId,
           r.userId,
           r.name,
           r.email,
           r.phone);

    found = 1;
}

    if (!found) {
        printf("No registrations available.\n");
    }

    /* Release the source file after all records have been displayed. */
    fclose(fp);
}

/* Search for and display a registration by ID. */
void searchRegistrationById(int id) {
    FILE *fp;
    Registration r;
    int found = 0;

    /* Open the registrations file before scanning for the requested ID. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL) {
        printf("No registration records found.\n");
        return;
    }

    while (fscanf(fp, "%d|%d|%d|%99[^|]|%99[^|]|%19[^\n]",
              &r.registrationId,
              &r.eventId,
              &r.userId,
              r.name,
              r.email,
              r.phone) == 6)
{
    if (r.registrationId == id)
    {
        /* Display all available fields and stop after the first exact match. */
        printf("\n========== REGISTRATION DETAILS ==========\n");
        printf("Registration ID : %d\n", r.registrationId);
        printf("Event ID        : %d\n", r.eventId);
        printf("User ID         : %d\n", r.userId);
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

/* Cancel any registration by ID for the administrator workflow. */
void cancelRegistration(int id) {
    FILE *fp, *temp;
    Registration r;
    int found = 0;

    /* Read the original file so only the requested record is omitted. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL) {
        printf("No registration records found.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "w");

    /* The temporary file is used before replacing the original data file. */
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

while (fscanf(fp, "%d|%d|%d|%99[^|]|%99[^|]|%19[^\n]",
              &r.registrationId,
              &r.eventId,
              &r.userId,
              r.name,
              r.email,
              r.phone) == 6)
{
    if (r.registrationId == id)
    {
        /* Mark the cancellation target as found and omit it from the rewrite. */
        found = 1;
    }
    else
    {
        /* Copy every other registration unchanged to the temporary file. */
        fprintf(temp, "%d|%d|%d|%s|%s|%s\n",
                r.registrationId,
                r.eventId,
                r.userId,
                r.name,
                r.email,
                r.phone);
    }
}

    fclose(fp);
    fclose(temp);

    /* Replace the original file only after the target was located. */
    if (found) {
        if (remove(REGISTRATIONS_FILE) == 0 &&
            rename(TEMP_FILE, REGISTRATIONS_FILE) == 0) {
            printf("\nRegistration cancelled successfully!\n");
        } else {
            printf("Error updating registration file!\n");
        }
    } else {
        /* Clean up the temporary rewrite when no cancellation occurred. */
        remove(TEMP_FILE);
        printf("\nRegistration ID not found!\n");
    }
}




/* Allow a user to cancel only their own registration. */
void cancelRegistrationForUser(int id, int userId)
{
    /* This ownership-aware cancellation starts with a read-only source file. */
    FILE *fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo registration records found.\n");
        return;
    }

    FILE *temp = fopen(TEMP_FILE, "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file.\n");
        fclose(fp);
        return;
    }

    Registration r;
    int found = 0;
    int authorized = 0;

    /* Rewrite the file only in memory work order while checking ownership. */
    while (fscanf(fp, "%d|%d|%d|%99[^|]|%99[^|]|%19[^\n]",
                  &r.registrationId,
                  &r.eventId,
                  &r.userId,
                  r.name,
                  r.email,
                  r.phone) == 6)
    {
        if (r.registrationId == id)
        {
            found = 1;

            /* A matching ID is removable only when its stored user ID matches. */
            if (r.userId == userId)
            {
                authorized = 1;
                continue;
            }
        }

        fprintf(temp, "%d|%d|%d|%s|%s|%s\n",
                r.registrationId,
                r.eventId,
                r.userId,
                r.name,
                r.email,
                r.phone);
    }

    fclose(fp);
    fclose(temp);

    /* The requested registration must exist before ownership can be reported. */
    if (!found)
    {
        remove(TEMP_FILE);
        printf("\nRegistration ID not found.\n");
        return;
    }

    if (!authorized)
    {
        /* Delete the temporary copy and do not alter the original file. */
        remove(TEMP_FILE);
        printf("\nAccess denied: This registration does not belong to you.\n");
        return;
    }

    if (remove(REGISTRATIONS_FILE) == 0 &&
        rename(TEMP_FILE, REGISTRATIONS_FILE) == 0)
    {
        printf("\nYour registration was cancelled successfully!\n");
    }
    else
    {
        printf("\nError updating registration file.\n");
    }
}



