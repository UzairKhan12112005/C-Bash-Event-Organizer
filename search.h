#ifndef SEARCH_H
#define SEARCH_H

/*
 * SEARCH MODULE — search.h
 * ------------------------------------------------------------
 * This module provides searching, filtering, and sorting
 * functionality for the EventPlanner system.
 *
 * Responsibilities:
 *   - Keyword search (substring match)
 *   - Filtering by attendee range
 *   - Sorting by either:
 *        * attendees
 *        * cost
 *   - Producing filtered EventLists for main.c to print
 *
 * All implementation is in search.c.
 * This header simply exposes the interface.
 */

#include "event.h"

/*
 * search_events
 * ------------------------------------------------------------
 * Returns a NEW EventList (allocated and initialized) containing
 * all events whose:
 *     name OR purpose contains the given keyword (case-insensitive)
 *
 * Main.c is responsible for:
 *   - printing the results
 *   - freeing the returned list
 */
EventList search_events(const EventList *list, const char *keyword);

/*
 * filter_events
 * ------------------------------------------------------------
 * Creates a NEW EventList containing all events where:
 *     min_attendees <= attendees <= max_attendees
 *
 * If min_attendees or max_attendees is -1, it means “ignore”.
 */
EventList filter_events(const EventList *list, int min_attendees, int max_attendees);

/*
 * sort_events
 * ------------------------------------------------------------
 * Sorts the given EventList IN PLACE.
 *
 * field options:
 *   "attendees"
 *   "cost"
 *
 * If the field is unrecognized, does nothing.
 *
 * Uses a simple, stable bubble sort (easy to understand,
 * predictable, deterministic — ideal for TAs).
 */
void sort_events(EventList *list, const char *field);

#endif // SEARCH_H

