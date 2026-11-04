#ifndef EVENT_H
#define EVENT_H

#define TITLE_LENGTH 100
#define DESCRIPTION_LENGTH 300
#define DATE_LENGTH 11
#define TIME_LENGTH 6
#define VENUE_LENGTH 100

typedef struct {
    int id;
    char title[TITLE_LENGTH];
    char description[DESCRIPTION_LENGTH];

    char startDate[DATE_LENGTH];
    char endDate[DATE_LENGTH];

    char startTime[TIME_LENGTH];
    char endTime[TIME_LENGTH];

    char venue[VENUE_LENGTH];

} Event;

int createEvent(void);
void viewAllEvents(void);
int searchEventById(int id);
int updateEvent(int id);
int deleteEvent(int id);

#endif