#ifndef CONFLICT_H
#define CONFLICT_H

#include "event.h"

/* Check whether a venue has a scheduling conflict. */
int checkSchedulingConflict(const Event *newEvent, int excludeEventId);

#endif