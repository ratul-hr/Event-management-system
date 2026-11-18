#ifndef FEEDBACK_H
#define FEEDBACK_H

#define COMMENT_LENGTH 300

typedef struct {
    int feedbackId;
    int eventId;
    int rating;
    char comment[COMMENT_LENGTH];
} Feedback;

/* Feedback module functions */
int submitFeedback(void);
void viewAllFeedback(void);
void viewFeedbackByEvent(int eventId);
double calculateAverageRating(int eventId);

#endif