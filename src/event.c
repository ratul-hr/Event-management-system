#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/event.h"

#define EVENTS_FILE "data/events.txt"
#define TEMP_FILE "data/events.tmp"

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

    if (strchr(buffer, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        printf("Input is too long. Please try again.\n");
        return 0;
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

    if (file == NULL)
        return 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%d|%99[^|]|%299[^|]|%10[^|]|%5[^|]|%99[^\n]",
                   &event.id, event.title, event.description,
                   event.date, event.time, event.venue) == 6)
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