#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
#include "../include/event.h"
#include "../include/conflict.h"

/*
 * Event CRUD module:
 * Stores event records in a pipe-delimited text file and provides
 * validation, create, list, search, update, and delete operations.
 */

/* Forward declaration used by the validation helpers. */
static int readInput(const char *prompt, char *buffer, size_t size);

/* Text files used for event storage and atomic update/delete workflows. */
#define EVENTS_FILE "data/events.txt"
#define TEMP_FILE "data/events.tmp"

/* Check whether a year is a leap year. */
static int isLeapYear(int year)
{
    return (year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0));
}

/* Validate date in YYYY-MM-DD format. */
static int isValidDate(const char *date)
{
    int year, month, day;
    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (strlen(date) != 10)
        return 0;

    if (date[4] != '-' || date[7] != '-')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (date[i] < '0' || date[i] > '9')
            return 0;
    }

    if (sscanf(date, "%4d-%2d-%2d",
               &year, &month, &day) != 3)
        return 0;

    if (year < 1 || month < 1 || month > 12)
        return 0;

    if (isLeapYear(year))
        daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1])
        return 0;

    return 1;
}


/* Validate time in HH:MM format (24-hour clock). */
static int isValidTime(const char *time)
{
    int hour, minute;

    if (strlen(time) != 5)
        return 0;

    if (time[2] != ':')
        return 0;

    for (int i = 0; i < 5; i++)
    {
        if (i == 2)
            continue;

        if (time[i] < '0' || time[i] > '9')
            return 0;
    }

    if (sscanf(time, "%2d:%2d", &hour, &minute) != 2)
        return 0;

    if (hour < 0 || hour > 23)
        return 0;

    if (minute < 0 || minute > 59)
        return 0;

    return 1;
}




/* Check whether an event's start date and time are in the past. */
static int isEventStartInPast(const Event *event)
{
    time_t currentTime;
    struct tm *currentDateTime;

    int currentYear, currentMonth, currentDay;
    int currentHour, currentMinute;

    currentTime = time(NULL);
    currentDateTime = localtime(&currentTime);

    if (currentDateTime == NULL)
        return 1;

    currentYear = currentDateTime->tm_year + 1900;
    currentMonth = currentDateTime->tm_mon + 1;
    currentDay = currentDateTime->tm_mday;
    currentHour = currentDateTime->tm_hour;
    currentMinute = currentDateTime->tm_min;

    int eventYear, eventMonth, eventDay;
    int eventHour, eventMinute;

    sscanf(event->startDate, "%4d-%2d-%2d",
           &eventYear, &eventMonth, &eventDay);

    sscanf(event->startTime, "%2d:%2d",
           &eventHour, &eventMinute);

    if (eventYear < currentYear ||
        (eventYear == currentYear && eventMonth < currentMonth) ||
        (eventYear == currentYear && eventMonth == currentMonth &&
         eventDay < currentDay))
        return 1;

    if (eventYear == currentYear &&
        eventMonth == currentMonth &&
        eventDay == currentDay)
    {
        if (eventHour < currentHour ||
            (eventHour == currentHour && eventMinute < currentMinute))
            return 1;
    }

    return 0;
}




/* Validate that the event ends after it starts. */
static int isValidEventSchedule(const Event *event)
{
    int dateComparison;

    /* Lexicographic comparison works because dates use YYYY-MM-DD format. */
    dateComparison = strcmp(event->startDate, event->endDate);

    /* End date cannot be before start date. */
    if (dateComparison > 0)
        return 0;

    /* If dates are the same, compare the times. */
    if (dateComparison == 0)
    {
        if (strcmp(event->startTime, event->endTime) >= 0)
            return 0;
    }

    return 1;
}


/* Read and validate date with retry. */
static int readValidDate(const char *prompt,
                         char *buffer, size_t size)
{
    /* Keep prompting until the date is valid or input is cancelled. */
    while (1)
    {
        if (!readInput(prompt, buffer, size))
            return 0;

        if (isValidDate(buffer))
            return 1;

        printf("Invalid date! Use YYYY-MM-DD format "
               "with a valid calendar date.\n");
    }
}

/* Read and validate time with retry. */
static int readValidTime(const char *prompt,
                         char *buffer, size_t size)
{
    /* Keep prompting until the time is valid or input is cancelled. */
    while (1)
    {
        if (!readInput(prompt, buffer, size))
            return 0;

        if (isValidTime(buffer))
            return 1;

        printf("Invalid time! Use HH:MM format "
               "(00:00 to 23:59).\n");
    }
}




/* Read and validate a positive event capacity. */
static int readValidCapacity(const char *prompt, int *capacity)
{
    char buffer[32];
    char *endPointer;
    long value;

    while (1)
    {
        if (!readInput(prompt, buffer, sizeof(buffer)))
            return 0;

        errno = 0;
        value = strtol(buffer, &endPointer, 10);

        if (errno == ERANGE || endPointer == buffer ||
             *endPointer != '\0' || value <= 0 || value > INT_MAX)
        {
            printf("Invalid capacity! Enter a positive whole number.\n");
            continue;
        }

        *capacity = (int)value;
        return 1;
    }
}






/* Remove the newline character from a string. */
static void removeNewline(char *str)
{
    str[strcspn(str, "\n")] = '\0';
}

/* Read a line safely from the terminal. */
static int readInput(const char *prompt, char *buffer, size_t size)
{
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    /* Check whether the input exceeded the buffer. */
    if (strchr(buffer, '\n') == NULL)
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            printf("Input is too long. Please try again.\n");
            return 0;
        }
    }

    removeNewline(buffer);

    if (buffer[0] == '\0')
    {
        printf("Input cannot be empty.\n");
        return 0;
    }

    if (strchr(buffer, '|') != NULL)
    {
        printf("The character '|' is not allowed.\n");
        return 0;
    }

    return 1;
}

/* Check whether an event ID already exists. */
static int eventExists(int id)
{
    FILE *file = fopen(EVENTS_FILE, "r");
    Event event;
    char line[800];
    /* An absent event file contains no existing IDs. */
    if (file == NULL)
        return 0;

    /* Parse each record and compare its ID with the requested ID. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line,
           "%d|%99[^|]|%299[^|]|%10[^|]|%10[^|]|%5[^|]|%5[^|]|%99[^\n]",
           &event.id,
           event.title,
           event.description,
           event.startDate,
           event.endDate,
           event.startTime,
           event.endTime,
           event.venue) == 8)
        {
            if (event.id == id)
            {
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

/* Generate the next event ID. */
static int generateEventId(void)
{
    FILE *file = fopen(EVENTS_FILE, "r");
    char line[800];
    int id;
    int maxId = 100;

    if (file == NULL)
        return 101;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%d|", &id) == 1 && id > maxId)
            maxId = id;
    }

    fclose(file);
    return maxId + 1;
}

/* Create a new event and save it to the file. */
int createEvent(void)
{
    Event event;
    FILE *file;

    printf("\n========== CREATE NEW EVENT ==========\n\n");

    /* Start from the largest stored ID and allocate the next one. */
    event.id = generateEventId();

    /* Collect and validate the event title and description. */
    if (!readInput("Enter Event Title: ",
                   event.title, sizeof(event.title)))
        return 0;

    if (!readInput("Enter Event Description: ",
                   event.description, sizeof(event.description)))
        return 0;

/* Collect and validate the complete event schedule. */
if (!readValidDate("Enter Start Date (YYYY-MM-DD): ",
                   event.startDate, sizeof(event.startDate)))
    return 0;

if (!readValidDate("Enter End Date (YYYY-MM-DD): ",
                   event.endDate, sizeof(event.endDate)))
    return 0;
/* Collect and validate the start and end times in 24-hour format. */
if (!readValidTime("Enter Start Time (HH:MM): ",
                   event.startTime, sizeof(event.startTime)))
    return 0;

if (!readValidTime("Enter End Time (HH:MM): ",
                   event.endTime, sizeof(event.endTime)))
    return 0;

/* Prevent an event from ending before or at the start of an earlier schedule. */
if (!isValidEventSchedule(&event))
{
    printf("\nInvalid schedule! End date and time must be "
           "later than start date and time.\n");
    return 0;
}

    if (!readInput("Enter Event Venue: ",
                   event.venue, sizeof(event.venue)))
        return 0;


    /* Collect and validate the maximum participant capacity. */
    if (!readValidCapacity("Enter Maximum Participant Capacity: ",&event.capacity))
    return 0;    

    /* Prevent creating an event that starts in the past. */
 if (isEventStartInPast(&event))
    {
        printf("\nInvalid schedule! Events cannot start in the past.\n");
        return 0;
    }   

    /* Check whether the venue is already booked for this schedule. */
    int conflictResult = checkSchedulingConflict(&event, -1);

    if (conflictResult == 1)
    {
        printf("\n======================================\n");
        printf("   VENUE SCHEDULING CONFLICT!\n");
        printf("======================================\n");
        printf("This venue is already booked during\n");
        printf("the selected event schedule.\n");
        printf("Please choose another venue or schedule.\n");
        printf("======================================\n");
        return 0;
    }
    else if (conflictResult == -1)
    {
        printf("\nError: Unable to check scheduling conflicts.\n");
        return 0;
    }

    /* Guard against an ID collision before appending the record. */
    if (eventExists(event.id))
    {
        printf("\nError: Event ID already exists.\n");
        return 0;
    }

    /* Check whether the existing file ends with a newline. */
FILE *checkFile = fopen(EVENTS_FILE, "rb");

if (checkFile != NULL)
{
    fseek(checkFile, 0, SEEK_END);
    long fileSize = ftell(checkFile);

    if (fileSize > 0)
    {
        fseek(checkFile, -1, SEEK_END);
        int lastChar = fgetc(checkFile);

        fclose(checkFile);

        if (lastChar != '\n')
        {
            FILE *fixFile = fopen(EVENTS_FILE, "a");

            if (fixFile == NULL)
            {
                printf("\nError: Unable to fix event storage file.\n");
                return 0;
            }

            fputc('\n', fixFile);
            fclose(fixFile);
        }
    }
    else
    {
        fclose(checkFile);
    }
}

/* Open storage in append mode so existing records remain unchanged. */
file = fopen(EVENTS_FILE, "a");

if (file == NULL)
{
    printf("\nError: Unable to open event storage file.\n");
    return 0;
}



    /* Write one pipe-delimited record including event capacity. */
    if (fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%s|%d\n",
                event.id,
                event.title,
                event.description,
                event.startDate,
                event.endDate,
                event.startTime,
                event.endTime,
                event.venue,
                event.capacity) < 0)
    {
        printf("\nError: Unable to save event.\n");
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
    {
        printf("\nError: Unable to close event file properly.\n");
        return 0;
    }

    printf("\n======================================\n");
    printf("       EVENT CREATED SUCCESSFULLY!\n");
    printf("======================================\n");
    printf("Event ID: %d\n", event.id);
    printf("Title:    %s\n", event.title);
    printf("Start Date: %s\n", event.startDate);
    printf("End Date:   %s\n", event.endDate);
    printf("Start Time: %s\n", event.startTime);
    printf("End Time:   %s\n", event.endTime);
    printf("Venue:    %s\n", event.venue);
    printf("Capacity:   %d\n", event.capacity);
    printf("======================================\n");

    return 1;
}



/* Display all events stored in the file. */
void viewAllEvents(void)
{
    FILE *file;
    Event event;
    char line[800];
    int count = 0;
    int parsedFields;

    /* The file being absent means no events have been created yet. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return;
    }

    printf("\n========== ALL EVENTS ==========\n");

    /* Parse and print each valid pipe-delimited event record. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        parsedFields = sscanf(line,
            "%d|%99[^|]|%299[^|]|%10[^|]|%10[^|]|%5[^|]|%5[^|]|%99[^|]|%d",
            &event.id,
            event.title,
            event.description,
            event.startDate,
            event.endDate,
            event.startTime,
            event.endTime,
            event.venue,
            &event.capacity);

        if (parsedFields == 8 || parsedFields == 9)
        {
            /* Remove trailing newline from legacy records. */
            event.venue[strcspn(event.venue, "\r\n")] = '\0';

            printf("\nEvent ID:    %d\n", event.id);
            printf("Title:       %s\n", event.title);
            printf("Description: %s\n", event.description);
            printf("Start Date:  %s\n", event.startDate);
            printf("End Date:    %s\n", event.endDate);
            printf("Start Time:  %s\n", event.startTime);
            printf("End Time:    %s\n", event.endTime);
            printf("Venue:       %s\n", event.venue);

            if (parsedFields == 9)
                printf("Capacity:     %d participants\n", event.capacity);
            else
                printf("Capacity:     Not specified (legacy record)\n");

            printf("--------------------------------\n");

            count++;
        }
    }

    /* Close the file and report whether any event records were found. */
    fclose(file);

    if (count == 0)
        printf("\nNo valid events found.\n");
    else
        printf("\nTotal Events: %d\n", count);

    printf("================================\n");
}



/* Search for an event using its unique ID. */
int searchEventById(int id)
{
    FILE *file;
    Event event;
    char line[800];
    int parsedFields;

    /* Open the event record file before scanning for the ID. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        /* Parse both legacy and capacity-enabled event records. */
        parsedFields = sscanf(line,
            "%d|%99[^|]|%299[^|]|%10[^|]|%10[^|]|%5[^|]|%5[^|]|%99[^|]|%d",
            &event.id,
            event.title,
            event.description,
            event.startDate,
            event.endDate,
            event.startTime,
            event.endTime,
            event.venue,
            &event.capacity);

        if (parsedFields == 8 || parsedFields == 9)
        {
            /* Remove trailing newline characters from the venue. */
            event.venue[strcspn(event.venue, "\r\n")] = '\0';

            /* Stop as soon as the requested event is found. */
            if (event.id == id)
            {
                printf("\n========== EVENT FOUND ==========\n");

                printf("Event ID:    %d\n", event.id);
                printf("Title:       %s\n", event.title);
                printf("Description: %s\n", event.description);
                printf("Start Date:  %s\n", event.startDate);
                printf("End Date:    %s\n", event.endDate);
                printf("Start Time:  %s\n", event.startTime);
                printf("End Time:    %s\n", event.endTime);
                printf("Venue:       %s\n", event.venue);

                if (parsedFields == 9)
                    printf("Capacity:     %d participants\n", event.capacity);
                else
                    printf("Capacity:     Not specified (legacy record)\n");

                printf("=================================\n");

                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);

    printf("\nEvent with ID %d not found.\n", id);

    return 0;
}





/* Count active registrations for a specific event. */
static int countEventRegistrations(int eventId)
{
    FILE *file;
    char line[800];

    int registrationId;
    int registeredEventId;
    int count = 0;

    /* Open the registration records. */
    errno = 0;
    file = fopen("data/registrations.txt", "r");

    if (file == NULL)
    {
        /* No registration file means no participants yet. */
        if (errno == ENOENT)
            return 0;

        return -1;
    }

    /* Count registrations belonging to the requested event. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%d|%d|",
                   &registrationId, &registeredEventId) == 2)
        {
            if (registeredEventId == eventId)
                count++;
        }
    }

    /* Check for file-reading errors. */
    if (ferror(file))
    {
        fclose(file);
        return -1;
    }

    fclose(file);

    return count;
}




/* Update an existing event using its ID. */
int updateEvent(int id)
{
    FILE *file, *temp;
    Event event;
    char line[800];
    int found = 0;
    int parsedFields;

    /* Read all existing records and write updated output to a temporary file. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return 0;
    }

    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL)
    {
        printf("\nError: Unable to create temporary file.\n");
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        /* Parse both legacy and capacity-enabled event records. */
        parsedFields = sscanf(line,
            "%d|%99[^|]|%299[^|]|%10[^|]|%10[^|]|%5[^|]|%5[^|]|%99[^|]|%d",
            &event.id,
            event.title,
            event.description,
            event.startDate,
            event.endDate,
            event.startTime,
            event.endTime,
            event.venue,
            &event.capacity);

        if (parsedFields == 8 || parsedFields == 9)
        {
            /* Remove trailing newline characters from the venue. */
            event.venue[strcspn(event.venue, "\r\n")] = '\0';

            if (event.id == id)
            {
                found = 1;

                printf("\n========== UPDATE EVENT ==========\n");

                /* Show the existing values before collecting replacements. */
                printf("\nCurrent Event Details:\n");
                printf("Title:       %s\n", event.title);
                printf("Description: %s\n", event.description);
                printf("Start Date:  %s\n", event.startDate);
                printf("End Date:    %s\n", event.endDate);
                printf("Start Time:  %s\n", event.startTime);
                printf("End Time:    %s\n", event.endTime);
                printf("Venue:       %s\n", event.venue);

                if (parsedFields == 9)
                    printf("Capacity:     %d participants\n", event.capacity);
                else
                    printf("Capacity:     Not specified\n");

                printf("\nEnter New Event Details:\n");

                /* Replace editable fields after validating each input. */
                if (!readInput("New Title: ",
                               event.title, sizeof(event.title)) ||
                    !readInput("New Description: ",
                               event.description, sizeof(event.description)) ||
                    !readValidDate("New Start Date (YYYY-MM-DD): ",
                               event.startDate, sizeof(event.startDate)) ||
                    !readValidDate("New End Date (YYYY-MM-DD): ",
                               event.endDate, sizeof(event.endDate)) ||
                    !readValidTime("New Start Time (HH:MM): ",
                               event.startTime, sizeof(event.startTime)) ||
                    !readValidTime("New End Time (HH:MM): ",
                               event.endTime, sizeof(event.endTime)) ||
                    !readInput("New Venue: ",
                               event.venue, sizeof(event.venue)) ||
                    !readValidCapacity("New Maximum Participant Capacity: ",
                               &event.capacity))
                {
                    printf("\nUpdate cancelled due to invalid input.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }


                /* Count participants already registered for this event. */
                int registeredCount = countEventRegistrations(id);

                if (registeredCount == -1)
                {
                    printf("\nError: Unable to check existing registrations.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }

                /* Prevent capacity from falling below existing registrations. */
                if (event.capacity < registeredCount)
                {
                    printf("\nCAPACITY UPDATE REJECTED!\n");
                    printf("Current registrations: %d\n", registeredCount);
                    printf("Requested capacity: %d\n", event.capacity);
                    printf("New capacity cannot be lower than existing registrations.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }

                /* Validate the event's start and end schedule. */
                if (!isValidEventSchedule(&event))
                {
                    printf("\nInvalid schedule! End date and time must be "
                           "later than start date and time.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }

                /* Prevent updating an event to a schedule in the past. */
                if (isEventStartInPast(&event))
                {
                    printf("\nInvalid schedule! Events cannot start in the past.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }

                /* Check venue conflicts while excluding this event's own ID. */
                int conflictResult = checkSchedulingConflict(&event, id);

                if (conflictResult == 1)
                {
                    printf("\n======================================\n");
                    printf("   VENUE SCHEDULING CONFLICT!\n");
                    printf("======================================\n");
                    printf("The updated venue is already booked\n");
                    printf("during the selected event schedule.\n");
                    printf("Please choose another venue or schedule.\n");
                    printf("======================================\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }
                else if (conflictResult == -1)
                {
                    printf("\nError: Unable to check scheduling conflicts.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }
            }

            /* Write updated records with capacity included. */
            if (event.id == id)
            {
                if (fprintf(temp, "%d|%s|%s|%s|%s|%s|%s|%s|%d\n",
                            event.id,
                            event.title,
                            event.description,
                            event.startDate,
                            event.endDate,
                            event.startTime,
                            event.endTime,
                            event.venue,
                            event.capacity) < 0)
                {
                    printf("\nError: Unable to write updated records.\n");

                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);

                    return 0;
                }
            }
            else
            {
                /* Preserve unchanged records exactly as they were. */
                if (fputs(line, temp) == EOF)
                {
                    fclose(file);
                    fclose(temp);
                    remove(TEMP_FILE);
                    return 0;
                }
            }
        }
        else
        {
            /* Preserve records that cannot be parsed. */
            if (fputs(line, temp) == EOF)
            {
                fclose(file);
                fclose(temp);
                remove(TEMP_FILE);
                return 0;
            }
        }
    }

    /* Stop and clean up if the original file encountered a read error. */
    if (ferror(file))
    {
        printf("\nError reading event file.\n");

        fclose(file);
        fclose(temp);
        remove(TEMP_FILE);

        return 0;
    }

    fclose(file);

    if (fclose(temp) != 0)
    {
        printf("\nError: Unable to close temporary file.\n");
        remove(TEMP_FILE);
        return 0;
    }

    if (!found)
    {
        printf("\nEvent with ID %d not found.\n", id);
        remove(TEMP_FILE);
        return 0;
    }

    /* Replace the original file safely using a backup. */
    remove("data/events.bak");

    if (rename(EVENTS_FILE, "data/events.bak") != 0)
    {
        printf("\nError: Unable to create backup of event file.\n");
        remove(TEMP_FILE);
        return 0;
    }

    if (rename(TEMP_FILE, EVENTS_FILE) != 0)
    {
        printf("\nError: Unable to replace event file.\n");

        rename("data/events.bak", EVENTS_FILE);
        remove(TEMP_FILE);

        return 0;
    }

    /* Remove the backup after successful replacement. */
    remove("data/events.bak");

    printf("\nEvent updated successfully!\n");
    printf("Event ID: %d\n", id);

    return 1;
}





/* Delete an existing event using its ID. */
int deleteEvent(int id)
{
    FILE *file, *temp;
    char line[800];
    int currentId;
    int found = 0;

    /* Open the original event file. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return 0;
    }

    /* Create a temporary file. */
    temp = fopen(TEMP_FILE, "w");

    if (temp == NULL)
    {
        printf("\nError: Unable to create temporary file.\n");
        fclose(file);
        return 0;
    }

    /* Read every record from the original file. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        /* Extract the event ID. */
        if (sscanf(line, "%d|", &currentId) == 1)
        {
            if (currentId == id)
            {
                found = 1;

                /* Skip this record to delete it. */
                continue;
            }
        }

        /* Preserve all other records. */
        if (fputs(line, temp) == EOF)
        {
            printf("\nError writing temporary file.\n");

            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);

            return 0;
        }
    }

    /* Check for reading errors. */
    if (ferror(file))
    {
        printf("\nError reading event file.\n");

        fclose(file);
        fclose(temp);
        remove(TEMP_FILE);

        return 0;
    }

    fclose(file);

    if (fclose(temp) != 0)
    {
        printf("\nError closing temporary file.\n");
        remove(TEMP_FILE);
        return 0;
    }

    /* Check whether the requested event exists. */
    if (!found)
    {
        printf("\nEvent with ID %d not found.\n", id);

        remove(TEMP_FILE);
        return 0;
    }

    /* Back up the original file. */
    remove("data/events.bak");

    if (rename(EVENTS_FILE, "data/events.bak") != 0)
    {
        printf("\nError creating backup file.\n");
        remove(TEMP_FILE);
        return 0;
    }

    /* Replace the original file. */
    if (rename(TEMP_FILE, EVENTS_FILE) != 0)
    {
        printf("\nError replacing event file.\n");

        rename("data/events.bak", EVENTS_FILE);
        remove(TEMP_FILE);

        return 0;
    }

    /* Remove backup after successful replacement. */
    remove("data/events.bak");

    printf("\n====================================\n");
    printf("       EVENT DELETED SUCCESSFULLY!\n");
    printf("====================================\n");
    printf("Deleted Event ID: %d\n", id);
    printf("====================================\n");

    return 1;
}