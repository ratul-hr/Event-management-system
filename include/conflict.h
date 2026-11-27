#ifndef CONFLICT_H
#define CONFLICT_H

#include "event.h"

/*
 * Search saved events for a schedule conflict with the supplied event.
 *
 * newEvent:
 *   Candidate event containing the venue and schedule to check.
 *
 * excludeEventId:
 *   Existing event ID to ignore during an update. Pass -1 during creation
 *   because no existing record should be excluded.
 *
 * Returns:
 *   1 if the venue is already booked during an overlapping period,
 *   0 if no conflict is found, or
 *  -1 if the event file cannot be opened or read.
 */
int checkSchedulingConflict(const Event *newEvent, int excludeEventId);

#endif