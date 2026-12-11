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
 * Stores event records in a pipe-delimited CSV file and provides
 * validation, create, list, search, update, and delete operations.
 */

/* Forward declaration used by the validation helpers. */
static int readInput(const char *prompt, char *buffer, size_t size);

/* CSV files used for event storage and atomic update/delete workflows. */
#define EVENTS_FILE "data/events.csv"
#define TEMP_FILE "data/events.tmp"




/* Maximum number of fields in an event CSV record. */
#define CSV_FIELD_COUNT 9
#define CSV_FIELD_SIZE 300

/*
 * Parse one CSV line.
 * Supports quoted fields, commas inside quotes,
 * and escaped double quotes ("").
 */
static int parseCsvFields(
    const char *line,
    char fields[][CSV_FIELD_SIZE],
    int maxFields)
{
    int field = 0;
    int position = 0;
    int inQuotes = 0;
    int quoteClosed = 0;

    for (int i = 0; ; i++)
    {
        char ch = line[i];

        if (inQuotes)
        {
            if (ch == '\0')
                return 0;

            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    if (position >= CSV_FIELD_SIZE - 1)
                        return 0;

                    fields[field][position++] = '"';
                    i++;
                }
                else
                {
                    inQuotes = 0;
                    quoteClosed = 1;
                }
            }
            else
            {
                if (position >= CSV_FIELD_SIZE - 1)
                    return 0;

                fields[field][position++] = ch;
            }
        }
        else if (ch == ',' || ch == '\0' ||
                 ch == '\n' || ch == '\r')
        {
            fields[field][position] = '\0';

            if (ch == '\0' || ch == '\n' || ch == '\r')
                return field + 1;

            if (field + 1 >= maxFields)
                return 0;

            field++;
            position = 0;
            quoteClosed = 0;
        }
        else if (ch == '"')
        {
            if (position != 0 || quoteClosed)
                return 0;

            inQuotes = 1;
        }
        else
        {
            if (quoteClosed || position >= CSV_FIELD_SIZE - 1)
                return 0;

            fields[field][position++] = ch;
        }
    }
}

/* Copy a CSV field safely into an Event structure. */
static int copyCsvField(
    char *destination,
    size_t destinationSize,
    const char *source)
{
    size_t length = strlen(source);

    if (length >= destinationSize)
        return 0;

    strcpy(destination, source);
    return 1;
}

/* Convert one CSV record into an Event structure. */
static int parseEventCsvLine(const char *line, Event *event)
{
    char fields[CSV_FIELD_COUNT][CSV_FIELD_SIZE];
    char *endPointer;
    long value;

    if (line == NULL || event == NULL)
        return 0;

    if (parseCsvFields(line, fields, CSV_FIELD_COUNT)
        != CSV_FIELD_COUNT)
        return 0;

    /* Validate event ID. */
    errno = 0;
    value = strtol(fields[0], &endPointer, 10);

    if (errno == ERANGE || endPointer == fields[0] ||
        *endPointer != '\0' || value <= 0 || value > INT_MAX)
        return 0;

    event->id = (int)value;

    /* Copy the event's text fields safely. */
    if (!copyCsvField(event->title, sizeof(event->title), fields[1]) ||
        !copyCsvField(event->description, sizeof(event->description), fields[2]) ||
        !copyCsvField(event->startDate, sizeof(event->startDate), fields[3]) ||
        !copyCsvField(event->endDate, sizeof(event->endDate), fields[4]) ||
        !copyCsvField(event->startTime, sizeof(event->startTime), fields[5]) ||
        !copyCsvField(event->endTime, sizeof(event->endTime), fields[6]) ||
        !copyCsvField(event->venue, sizeof(event->venue), fields[7]))
        return 0;

    /* Validate event capacity. */
    errno = 0;
    value = strtol(fields[8], &endPointer, 10);

    if (errno == ERANGE || endPointer == fields[8] ||
        *endPointer != '\0' || value <= 0 || value > INT_MAX)
        return 0;

    event->capacity = (int)value;

    return 1;
}




/* Write a CSV field with proper quotation and escaping. */
static int writeCsvField(FILE *file, const char *value)
{
    if (fputc('"', file) == EOF)
        return 0;

    while (*value != '\0')
    {
        if (*value == '"')
        {
            if (fputc('"', file) == EOF ||
                fputc('"', file) == EOF)
                return 0;
        }
        else
        {
            if (fputc(*value, file) == EOF)
                return 0;
        }

        value++;
    }

    return fputc('"', file) != EOF;
}

/* Write one complete event record in CSV format. */
static int writeEventCsvRecord(FILE *file, const Event *event)
{
    if (fprintf(file, "%d,", event->id) < 0)
        return 0;

    if (!writeCsvField(file, event->title) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->description) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->startDate) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->endDate) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->startTime) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->endTime) ||
        fputc(',', file) == EOF ||
        !writeCsvField(file, event->venue) ||
        fprintf(file, ",%d\n", event->capacity) < 0)
    {
        return 0;
    }

    return 1;
}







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
/* Check whether an event ID already exists. */
static int eventExists(int id)
{
    FILE *file = fopen(EVENTS_FILE, "r");
    Event event;
    char line[1200];

    if (file == NULL)
        return 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (parseEventCsvLine(line, &event) &&
            event.id == id)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

/* Generate the next event ID. */
static int generateEventId(void)
{
    FILE *file = fopen(EVENTS_FILE, "r");
    char line[1200];
    Event event;
    int maxId = 100;

    if (file == NULL)
        return 101;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (parseEventCsvLine(line, &event) &&
            event.id > maxId)
        {
            maxId = event.id;
        }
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

/* Open the CSV file for appending and reading. */
file = fopen(EVENTS_FILE, "a+");

if (file == NULL)
{
    printf("\nError: Unable to open event CSV file.\n");
    return 0;
}

/* Check whether the CSV file is empty. */
if (fseek(file, 0, SEEK_END) != 0)
{
    fclose(file);
    return 0;
}

long fileSize = ftell(file);

/* Write the CSV header when creating a new file. */
if (fileSize == 0)
{
    if (fprintf(file,
        "id,title,description,startDate,endDate,"
        "startTime,endTime,venue,capacity\n") < 0)
    {
        printf("\nError: Unable to write CSV header.\n");
        fclose(file);
        return 0;
    }
}
else
{
    /* Ensure the previous record ends with a newline. */
    if (fseek(file, -1, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    int lastChar = fgetc(file);

    if (lastChar != '\n')
    {
        if (fseek(file, 0, SEEK_END) != 0 ||
            fputc('\n', file) == EOF)
        {
            fclose(file);
            return 0;
        }
    }
}

/* Append the new event as a CSV record. */
if (!writeEventCsvRecord(file, &event))
{
    printf("\nError: Unable to save event.\n");
    fclose(file);
    return 0;
}

if (fclose(file) != 0)
{
    printf("\nError: Unable to close event CSV file properly.\n");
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



/* Display all events stored in the CSV file. */
void viewAllEvents(void)
{
    FILE *file;
    Event event;
    char line[1200];
    int count = 0;

    /* Open the event CSV file. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return;
    }

    printf("\n========== ALL EVENTS ==========\n");

    /* Read and parse each CSV record. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        /*
         * The CSV header is automatically skipped because
         * it cannot be parsed as an event record.
         */
        if (parseEventCsvLine(line, &event))
        {
            printf("\nEvent ID:    %d\n", event.id);
            printf("Title:       %s\n", event.title);
            printf("Description: %s\n", event.description);
            printf("Start Date:  %s\n", event.startDate);
            printf("End Date:    %s\n", event.endDate);
            printf("Start Time:  %s\n", event.startTime);
            printf("End Time:    %s\n", event.endTime);
            printf("Venue:       %s\n", event.venue);
            printf("Capacity:    %d participants\n", event.capacity);

            printf("--------------------------------\n");

            count++;
        }
    }

    /* Check for file-reading errors. */
    if (ferror(file))
    {
        printf("\nError reading event CSV file.\n");
        fclose(file);
        return;
    }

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
    char line[1200];

    /* Open the event CSV file. */
    file = fopen(EVENTS_FILE, "r");

    if (file == NULL)
    {
        printf("\nNo events found.\n");
        return 0;
    }

    /* Read and parse each CSV record. */
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (parseEventCsvLine(line, &event))
        {
            /* Check whether this is the requested event. */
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
                printf("Capacity:    %d participants\n", event.capacity);

                printf("=================================\n");

                fclose(file);
                return 1;
            }
        }
    }

    if (ferror(file))
    {
        printf("\nError reading event CSV file.\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    printf("\nEvent with ID %d not found.\n", id);

    return 0;
}





/* Count active registrations for a specific event. */
static int countEventRegistrations(int eventId)
{
    FILE *file;
    char line[2000];
    char *end;

    long registrationId;
    long registeredEventId;
    int count = 0;

    /* Open the CSV registration records. */
    errno = 0;
    file = fopen("data/registrations.csv", "r");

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
        /* Extract the registration ID. */
        registrationId = strtol(line, &end, 10);

        if (end == line || *end != ',')
            continue;

        /* Extract the event ID. */
        registeredEventId = strtol(end + 1, &end, 10);

        if (end == line || *end != ',')
            continue;

        if (registrationId > 0 &&
            registeredEventId == eventId)
        {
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
    char line[1200];
    char header[] = "id,title,description,startDate,endDate,"
                    "startTime,endTime,venue,capacity";
    int found = 0;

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

    /* Write the CSV header to the temporary file. */
    if (fprintf(temp, "%s\n", header) < 0)
    {
        printf("\nError: Unable to write CSV header.\n");
        fclose(file);
        fclose(temp);
        remove(TEMP_FILE);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        /* Skip the existing CSV header. */
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, header) == 0)
            continue;

        /* Parse the current CSV event record. */
        if (!parseEventCsvLine(line, &event))
        {
            printf("\nError: Invalid event record found in CSV file.\n");
            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);
            return 0;
        }

        if (event.id == id)
        {
            found = 1;

            printf("\n========== UPDATE EVENT ==========\n");

            printf("\nCurrent Event Details:\n");
            printf("Title:       %s\n", event.title);
            printf("Description: %s\n", event.description);
            printf("Start Date:  %s\n", event.startDate);
            printf("End Date:    %s\n", event.endDate);
            printf("Start Time:  %s\n", event.startTime);
            printf("End Time:    %s\n", event.endTime);
            printf("Venue:       %s\n", event.venue);
            printf("Capacity:    %d participants\n", event.capacity);

            printf("\nEnter New Event Details:\n");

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

            /* Count existing registrations for this event. */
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

            /* Validate the event schedule. */
            if (!isValidEventSchedule(&event))
            {
                printf("\nInvalid schedule! End date and time must "
                       "be later than start date and time.\n");

                fclose(file);
                fclose(temp);
                remove(TEMP_FILE);
                return 0;
            }

            /* Prevent scheduling an event in the past. */
            if (isEventStartInPast(&event))
            {
                printf("\nInvalid schedule! Events cannot start in the past.\n");

                fclose(file);
                fclose(temp);
                remove(TEMP_FILE);
                return 0;
            }

            /* Check venue conflicts, excluding this event's own ID. */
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

        /* Write the event record in CSV format. */
        if (!writeEventCsvRecord(temp, &event))
        {
            printf("\nError: Unable to write event CSV record.\n");

            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);
            return 0;
        }
    }

    if (ferror(file))
    {
        printf("\nError reading event CSV file.\n");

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

    remove("data/events.bak");

    printf("\nEvent updated successfully!\n");
    printf("Event ID: %d\n", id);

    return 1;
}




/* Delete an existing event using its ID. */
int deleteEvent(int id)
{
    FILE *file, *temp;
    Event event;
    char line[1200];
    const char *header =
        "id,title,description,startDate,endDate,"
        "startTime,endTime,venue,capacity";

    int found = 0;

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

    /* Write the CSV header. */
    if (fprintf(temp, "%s\n", header) < 0)
    {
        printf("\nError: Unable to write CSV header.\n");
        fclose(file);
        fclose(temp);
        remove(TEMP_FILE);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        /* Skip the existing CSV header. */
        if (strcmp(line, header) == 0)
            continue;

        /* Parse the current event record. */
        if (!parseEventCsvLine(line, &event))
        {
            printf("\nError: Invalid event record found in CSV file.\n");
            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);
            return 0;
        }

        /* Skip the event that needs to be deleted. */
        if (event.id == id)
        {
            found = 1;
            continue;
        }

        /* Preserve all other events in CSV format. */
        if (!writeEventCsvRecord(temp, &event))
        {
            printf("\nError: Unable to write event CSV record.\n");
            fclose(file);
            fclose(temp);
            remove(TEMP_FILE);
            return 0;
        }
    }

    if (ferror(file))
    {
        printf("\nError reading event CSV file.\n");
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

    /* Create a backup before replacing the original CSV file. */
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

    remove("data/events.bak");

    printf("\nEvent deleted successfully!\n");
    printf("Event ID: %d\n", id);

    return 1;
}