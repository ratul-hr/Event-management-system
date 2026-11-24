#ifndef FEEDBACK_H
#define FEEDBACK_H

/* Maximum length available for a feedback comment, excluding its terminator. */
#define COMMENT_LENGTH 300

/* Represents one piece of feedback submitted for an event. */
typedef struct {
    int feedbackId;                 /* Unique feedback identifier. */
    int eventId;                    /* Identifier of the associated event. */
    int rating;                     /* Rating on the supported 1-to-5 scale. */
    char comment[COMMENT_LENGTH];   /* Written feedback from the participant. */
} Feedback;

/* Public feedback submission and reporting operations. */
int submitFeedback(void);
void viewAllFeedback(void);
void viewFeedbackByEvent(int eventId);
double calculateAverageRating(int eventId);

#endif