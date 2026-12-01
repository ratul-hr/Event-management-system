#ifndef EVENT_H
#define EVENT_H

/* Maximum character counts for event text fields, excluding string terminators. */
#define TITLE_LENGTH 100
#define DESCRIPTION_LENGTH 300
#define DATE_LENGTH 11
#define TIME_LENGTH 6
#define VENUE_LENGTH 100

/*
 * Represents one event stored in the event management system.
 * Dates use YYYY-MM-DD format and times use HH:MM format.
 */
typedef struct {
    int id;                              /* Unique event identifier. */
    char title[TITLE_LENGTH];            /* Event title. */
    char description[DESCRIPTION_LENGTH]; /* Event description. */

    char startDate[DATE_LENGTH];         /* Event start date. */
    char endDate[DATE_LENGTH];           /* Event end date. */

    char startTime[TIME_LENGTH];         /* Event start time. */
    char endTime[TIME_LENGTH];           /* Event end time. */

    char venue[VENUE_LENGTH];            /* Event location. */
    
    int capacity;                        /* Maximum number of participants. */

} Event;

/* Public event management operations. */
int createEvent(void);
void viewAllEvents(void);
int searchEventById(int id);
int updateEvent(int id);
int deleteEvent(int id);

#endif