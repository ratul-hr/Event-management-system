#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/registration.h"

#define REGISTRATIONS_FILE "data/registrations.csv"
#define TEMP_FILE "data/registrations.tmp"
#define CSV_FIELD_COUNT 6
#define CSV_FIELD_SIZE 300

/*
 * Registration module:
 * Stores event registrations and supports listing, searching,
 * cancelling, and ownership-restricted cancellation.
 *
 * Records use CSV format:
 * registrationId,eventId,userId,name,email,phone
 */

/* Read a line safely and remove its newline terminator. */
void readInput(char *buffer, int size) {
    /* fgets reads at most size characters and preserves the newline on success. */
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}



/* Parse a CSV line while supporting quoted fields and escaped quotes. */
static int parseCsvFields(
    const char *line,
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE])
{
    int field = 0;
    int position = 0;
    int inQuotes = 0;
    int afterQuote = 0;
    int atFieldStart = 1;

    for (int i = 0; line[i] != '\0'; i++)
    {
        char ch = line[i];

        if (inQuotes)
        {
            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    ch = '"';
                    i++;
                }
                else
                {
                    inQuotes = 0;
                    afterQuote = 1;
                    continue;
                }
            }

            if (position >= CSV_FIELD_SIZE - 1)
                return 0;

            fields[field][position++] = ch;
        }
        else if (afterQuote)
        {
            if (ch == ',')
            {
                fields[field][position] = '\0';
                field++;

                if (field >= CSV_FIELD_COUNT)
                    return 0;

                position = 0;
                atFieldStart = 1;
                afterQuote = 0;
            }
            else if (ch == '\n' || ch == '\r')
            {
                break;
            }
            else
            {
                return 0;
            }
        }
        else if (atFieldStart && ch == '"')
        {
            inQuotes = 1;
            atFieldStart = 0;
        }
        else if (ch == ',')
        {
            fields[field][position] = '\0';
            field++;

            if (field >= CSV_FIELD_COUNT)
                return 0;

            position = 0;
            atFieldStart = 1;
        }
        else if (ch == '\n' || ch == '\r')
        {
            break;
        }
        else
        {
            if (ch == '"' || position >= CSV_FIELD_SIZE - 1)
                return 0;

            fields[field][position++] = ch;
            atFieldStart = 0;
        }
    }

    if (inQuotes)
        return 0;

    fields[field][position] = '\0';

    return field == CSV_FIELD_COUNT - 1;
}




/* Convert one CSV record into a Registration structure. */
static int parseRegistrationCsvLine(
    const char *line,
    Registration *r)
{
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE];
    char *end;
    long value;

    if (r == NULL || !parseCsvFields(line, fields))
        return 0;

    value = strtol(fields[0], &end, 10);
    if (*fields[0] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
        return 0;

    r->registrationId = (int)value;

    value = strtol(fields[1], &end, 10);
    if (*fields[1] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
        return 0;

    r->eventId = (int)value;

    value = strtol(fields[2], &end, 10);
    if (*fields[2] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
        return 0;

    r->userId = (int)value;

    if (strlen(fields[3]) >= sizeof(r->name) ||
        strlen(fields[4]) >= sizeof(r->email) ||
        strlen(fields[5]) >= sizeof(r->phone))
        return 0;

    strcpy(r->name, fields[3]);
    strcpy(r->email, fields[4]);
    strcpy(r->phone, fields[5]);

    return 1;
}




/* Write one CSV field, escaping quotes when necessary. */
static void writeCsvField(FILE *fp, const char *value)
{
    fputc('"', fp);

    while (*value != '\0')
    {
        if (*value == '"')
            fputc('"', fp);

        fputc(*value, fp);
        value++;
    }

    fputc('"', fp);
}

/* Write a complete registration record in CSV format. */
static void writeRegistrationCsvRecord(FILE *fp, const Registration *r)
{
    fprintf(fp, "%d,%d,%d,",
            r->registrationId,
            r->eventId,
            r->userId);

    writeCsvField(fp, r->name);
    fputc(',', fp);

    writeCsvField(fp, r->email);
    fputc(',', fp);

    writeCsvField(fp, r->phone);
    fputc('\n', fp);
}





/* Extract an event ID and capacity from a CSV event record. */
static int parseEventCapacityCsvLine(
    const char *line,
    int *eventId,
    int *capacity)
{
    char fields[9][300];
    int field = 0;
    int position = 0;
    int inQuotes = 0;
    int afterQuote = 0;
    int atFieldStart = 1;
    char *end;
    long value;

    for (int i = 0; line[i] != '\0'; i++)
    {
        char ch = line[i];

        if (inQuotes)
        {
            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    i++;
                    ch = '"';
                }
                else
                {
                    inQuotes = 0;
                    afterQuote = 1;
                    continue;
                }
            }

            if (position >= 299)
                return 0;

            fields[field][position++] = ch;
        }
        else if (afterQuote)
        {
            if (ch == ',')
            {
                fields[field][position] = '\0';
                field++;

                if (field >= 9)
                    return 0;

                position = 0;
                atFieldStart = 1;
                afterQuote = 0;
            }
            else if (ch == '\n' || ch == '\r')
            {
                break;
            }
            else
            {
                return 0;
            }
        }
        else if (atFieldStart && ch == '"')
        {
            inQuotes = 1;
            atFieldStart = 0;
        }
        else if (ch == ',')
        {
            fields[field][position] = '\0';
            field++;

            if (field >= 9)
                return 0;

            position = 0;
            atFieldStart = 1;
        }
        else if (ch == '\n' || ch == '\r')
        {
            break;
        }
        else
        {
            if (ch == '"' || position >= 299)
                return 0;

            fields[field][position++] = ch;
            atFieldStart = 0;
        }
    }

    if (inQuotes)
        return 0;

    fields[field][position] = '\0';

    if (field != 7 && field != 8)
    return 0;


    /* Extract and validate the event ID. */
    value = strtol(fields[0], &end, 10);

    if (fields[0][0] == '\0' || *end != '\0' ||
        value <= 0 || value > 2147483647L)
    {
        return 0;
    }

    *eventId = (int)value;

    /* Older event records without a capacity are treated as unlimited. */
    if (field == 7)
    {
        *capacity = -1;
    }
    else
    {
        value = strtol(fields[8], &end, 10);

        if (*fields[8] == '\0' || *end != '\0' ||
            value < -1 || value > 2147483647L)
            return 0;

        *capacity = (int)value;
    }
    return 1;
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
int getNextRegistrationId(void)
{
    FILE *fp;
    Registration r;
    char line[2000];
    int maxId = 0;

    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Skip the CSV header and ignore invalid records. */
        if (parseRegistrationCsvLine(line, &r))
        {
            if (r.registrationId > maxId)
            {
                maxId = r.registrationId;
            }
        }
    }

    fclose(fp);

    return maxId + 1;
}





/* Check whether an event has reached its participant capacity. */
static int isEventFull(int eventId)
{
    FILE *eventFile;
    FILE *registrationFile;

    char eventLine[2000];
    char registrationLine[2000];

    int currentEventId;
    int capacity = -1;
    int registeredCount = 0;
    int foundEvent = 0;

    Registration r;

    /* Open the CSV event storage file. */
    eventFile = fopen("data/events.csv", "r");

    if (eventFile == NULL)
    {
        printf("\nError: Unable to open event records.\n");
        return -1;
    }

    /* Find the requested event and retrieve its capacity. */
    while (fgets(eventLine, sizeof(eventLine), eventFile) != NULL)
    {
        if (parseEventCapacityCsvLine(
                eventLine, &currentEventId, &capacity))
        {
            if (currentEventId == eventId)
            {
                foundEvent = 1;
                break;
            }
        }
    }

    fclose(eventFile);

    if (!foundEvent)
    {
        printf("\nError: Event not found.\n");
        return -1;
    }

    /* Events without a specified capacity are treated as unlimited. */
    if (capacity == -1)
    {
        return 0;
    }

    /* Open the CSV registration file to count existing participants. */
    registrationFile = fopen(REGISTRATIONS_FILE, "r");

    if (registrationFile != NULL)
    {
        while (fgets(registrationLine,
                     sizeof(registrationLine),
                     registrationFile) != NULL)
        {
            if (parseRegistrationCsvLine(registrationLine, &r))
            {
                if (r.eventId == eventId)
                {
                    registeredCount++;
                }
            }
        }

        fclose(registrationFile);
    }

    /* Return whether the number of registrations reached the limit. */
    return registeredCount >= capacity;
}





/* Check whether a user has already registered for an event. */
static int hasUserRegisteredForEvent(int userId, int eventId)
{
    FILE *file;
    char line[2000];
    Registration r;

    /* Open existing CSV registration records. */
    file = fopen(REGISTRATIONS_FILE, "r");

    if (file == NULL)
    {
        return 0;
    }

    /* Search for an existing registration by this user. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (parseRegistrationCsvLine(line, &r))
        {
            if (r.eventId == eventId && r.userId == userId)
            {
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}




/* Collect participant details and append a new registration. */
void registerForEvent(int userId)
{
    FILE *fp;
    Registration r;

    printf("\n========== EVENT REGISTRATION ==========\n");

    /* Allocate a new registration ID. */
    r.registrationId = getNextRegistrationId();

    /* Attach the authenticated user's ID. */
    r.userId = userId;

    /* Collect and validate the event ID. */
    r.eventId = readPositiveInt("Enter Event ID: ");

    if (r.eventId == -1)
    {
        return;
    }

    /* Prevent duplicate registrations. */
    if (hasUserRegisteredForEvent(userId, r.eventId))
    {
        printf("\nREGISTRATION FAILED: You are already registered "
               "for this event!\n");
        return;
    }

    /* Check event capacity. */
    int capacityStatus = isEventFull(r.eventId);

    if (capacityStatus == -1)
    {
        return;
    }

    if (capacityStatus == 1)
    {
        printf("\nREGISTRATION FAILED: This event is full!\n");
        return;
    }

    /* Collect participant information. */
    printf("Enter Participant Name: ");
    readInput(r.name, NAME_LENGTH);

    if (strlen(r.name) == 0)
    {
        printf("Invalid name!\n");
        return;
    }

    printf("Enter Email Address: ");
    readInput(r.email, EMAIL_LENGTH);

    if (strlen(r.email) == 0 || strchr(r.email, '@') == NULL)
    {
        printf("Invalid email address!\n");
        return;
    }

    printf("Enter Phone Number: ");
    readInput(r.phone, PHONE_LENGTH);

    if (strlen(r.phone) == 0)
    {
        printf("Invalid phone number!\n");
        return;
    }

    /* Open the CSV file for appending and reading. */
    fp = fopen(REGISTRATIONS_FILE, "a+");

    if (fp == NULL)
    {
        printf("Error opening registrations.csv!\n");
        return;
    }

    /* Write the CSV header if the file is empty. */
    fseek(fp, 0, SEEK_END);

    if (ftell(fp) == 0)
    {
        fprintf(fp, "registrationId,eventId,userId,name,email,phone\n");
    }

    /* Write the registration as a CSV record. */
    writeRegistrationCsvRecord(fp, &r);

    if (ferror(fp))
    {
        printf("Error writing registration data!\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    printf("\nRegistration successful!\n");
    printf("Registration ID: %d\n", r.registrationId);
}




/* Display all stored registration records. */
void viewAllRegistrations(void)
{
    FILE *fp;
    Registration r;
    char line[2000];
    int found = 0;

    /* Open the CSV registration file. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo registration records found.\n");
        return;
    }

    printf("\n============= ALL REGISTRATIONS =============\n");

    printf("%-10s %-10s %-10s %-20s %-25s %-15s\n",
           "Reg ID", "Event ID", "User ID",
           "Name", "Email", "Phone");

    printf("--------------------------------------------------------------------------\n");

    /* Read and display each valid CSV registration record. */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (parseRegistrationCsvLine(line, &r))
        {
            printf("%-10d %-10d %-10d %-20s %-25s %-15s\n",
                   r.registrationId,
                   r.eventId,
                   r.userId,
                   r.name,
                   r.email,
                   r.phone);

            found = 1;
        }
    }

    if (!found)
    {
        printf("No registrations available.\n");
    }

    fclose(fp);
}

/* Display registrations belonging only to the logged-in user. */
void viewMyRegistrations(int userId)
{
    FILE *fp;
    Registration r;
    char line[2000];
    int found = 0;

    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nYou have no registrations yet.\n");
        return;
    }

    printf("\n========== MY REGISTRATIONS ==========\n");

    printf("%-10s %-10s %-20s %-25s %-15s\n",
           "Reg ID", "Event ID", "Name", "Email", "Phone");

    printf("---------------------------------------------------------------------\n");

    /* Read CSV records and filter by the authenticated user's ID. */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (parseRegistrationCsvLine(line, &r))
        {
            if (r.userId == userId)
            {
                printf("%-10d %-10d %-20s %-25s %-15s\n",
                       r.registrationId,
                       r.eventId,
                       r.name,
                       r.email,
                       r.phone);

                found = 1;
            }
        }
    }

    if (!found)
    {
        printf("You have not registered for any events.\n");
    }

    fclose(fp);
}


/* Search for and display a registration by ID. */
void searchRegistrationById(int id)
{
    FILE *fp;
    Registration r;
    char line[2000];
    int found = 0;

    /* Open the CSV registration file. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("No registration records found.\n");
        return;
    }

    /* Search through the CSV records. */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (parseRegistrationCsvLine(line, &r))
        {
            if (r.registrationId == id)
            {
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
    }

    if (!found)
    {
        printf("\nRegistration not found!\n");
    }

    fclose(fp);
}

/* Cancel any registration by ID for the administrator workflow. */
void cancelRegistration(int id)
{
    FILE *fp, *temp;
    Registration r;
    char line[2000];
    int found = 0;
    int error = 0;

    /* Open the original CSV registration file. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("No registration records found.\n");
        return;
    }

    /* Create a temporary CSV file. */
    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL)
    {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    /* Write the CSV header to the temporary file. */
    fprintf(temp, "registrationId,eventId,userId,name,email,phone\n");

    /* Read and process each registration record. */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Skip the original CSV header. */
        if (strncmp(line, "registrationId,eventId,userId", 29) == 0)
        {
            continue;
        }

        /* Stop if a registration record cannot be parsed. */
        if (!parseRegistrationCsvLine(line, &r))
        {
            error = 1;
            break;
        }

        if (r.registrationId == id)
        {
            found = 1;
        }
        else
        {
            /* Preserve all registrations except the cancellation target. */
            writeRegistrationCsvRecord(temp, &r);
        }
    }

    if (ferror(fp) || ferror(temp))
    {
        error = 1;
    }

    fclose(fp);
    fclose(temp);

    if (error)
    {
        remove(TEMP_FILE);
        printf("Error processing registration records!\n");
        return;
    }

    if (found)
    {
        /* Preserve the original file before replacing it. */
        remove("data/registrations.bak");

        if (rename(REGISTRATIONS_FILE, "data/registrations.bak") != 0)
        {
            remove(TEMP_FILE);
            printf("Error creating registration backup!\n");
            return;
        }

        if (rename(TEMP_FILE, REGISTRATIONS_FILE) == 0)
        {
            remove("data/registrations.bak");
            printf("\nRegistration cancelled successfully!\n");
        }
        else
        {
            /* Restore the original file if replacement fails. */
            rename("data/registrations.bak", REGISTRATIONS_FILE);
            remove(TEMP_FILE);
            printf("Error updating registration file!\n");
        }
    }
    else
    {
        remove(TEMP_FILE);
        printf("\nRegistration ID not found!\n");
    }
}



/* Allow a user to cancel only their own registration. */
void cancelRegistrationForUser(int id, int userId)
{
    FILE *fp;
    FILE *temp;

    Registration r;
    char line[2000];

    int found = 0;
    int authorized = 0;
    int error = 0;

    /* Open the original CSV registration file. */
    fp = fopen(REGISTRATIONS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo registration records found.\n");
        return;
    }

    /* Create a temporary CSV file. */
    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file.\n");
        fclose(fp);
        return;
    }

    /* Write the CSV header. */
    fprintf(temp, "registrationId,eventId,userId,name,email,phone\n");

    /* Read and process every registration record. */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Skip the CSV header. */
        if (strncmp(line, "registrationId,eventId,userId",
                     strlen("registrationId,eventId,userId")) == 0)
        {
            continue;
        }

        if (!parseRegistrationCsvLine(line, &r))
        {
            error = 1;
            break;
        }

        if (r.registrationId == id)
        {
            found = 1;

            /* Remove the record only if it belongs to the logged-in user. */
            if (r.userId == userId)
            {
                authorized = 1;
                continue;
            }
        }

        /* Preserve all records that are not authorized for removal. */
        writeRegistrationCsvRecord(temp, &r);
    }

    if (ferror(fp) || ferror(temp))
    {
        error = 1;
    }

    fclose(fp);
    fclose(temp);

    if (error)
    {
        remove(TEMP_FILE);
        printf("\nError processing registration records.\n");
        return;
    }

    /* Check whether the requested registration exists. */
    if (!found)
    {
        remove(TEMP_FILE);
        printf("\nRegistration ID not found.\n");
        return;
    }

    /* Prevent unauthorized users from cancelling another user's registration. */
    if (!authorized)
    {
        remove(TEMP_FILE);
        printf("\nAccess denied: This registration does not belong to you.\n");
        return;
    }

    /* Create a backup before replacing the original CSV file. */
    remove("data/registrations.bak");

    if (rename(REGISTRATIONS_FILE, "data/registrations.bak") != 0)
    {
        remove(TEMP_FILE);
        printf("\nError creating registration backup.\n");
        return;
    }

    if (rename(TEMP_FILE, REGISTRATIONS_FILE) == 0)
    {
        remove("data/registrations.bak");
        printf("\nYour registration was cancelled successfully!\n");
    }
    else
    {
        /* Restore the original file if replacement fails. */
        rename("data/registrations.bak", REGISTRATIONS_FILE);
        remove(TEMP_FILE);

        printf("\nError updating registration file.\n");
    }
}