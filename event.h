#ifndef EVENT_H
#define EVENT_H

/*
 * EVENT MODULE — event.h
 * ------------------------------------------------------------
 * This module defines the core data structures used throughout
 * the EventPlanner application.
 *
 * Responsibilities:
 *  - Define the Event struct (the core unit of data)
 *  - Define the EventList dynamic array container
 *  - Provide function prototypes for:
 *      * initialization
 *      * cleanup
 *      * adding events
 *      * deleting events
 *      * printing events
 *      * listing events
 *
 * This module contains **NO logic**—only declarations.
 * All implementation lives in event.c.
 *
 * This separation follows the Team Assignment requirement
 * for modular design with .c/.h pairs.
 */

#include <stdio.h>

#define MAX_NAME_LEN 100          // Maximum length for event name
#define MAX_PURPOSE_LEN 200       // Maximum length for event purpose/description
#define MAX_NOTES_LEN 200         // Maximum length for notes field

/*
 * Event
 * ------------------------------------------------------------
 * Represents a single event record.
 * Contains:
 *  - name        (string)
 *  - purpose     (string)
 *  - attendees   (integer)
 *  - cost        (double)
 *  - notes       (optional string)
 *
 * All fixed-length strings are sized according to assignment norms
 * for safe static allocation (easier testing than dynamic).
 */
typedef struct {
    char name[MAX_NAME_LEN];
    char purpose[MAX_PURPOSE_LEN];
    int attendees;
    double cost;
    char notes[MAX_NOTES_LEN];
} Event;

/*
 * EventList
 * ------------------------------------------------------------
 * A growable array container for Event objects.
 * Managed manually using malloc/realloc.
 *
 * Fields:
 *  - events   pointer to heap-allocated Event array
 *  - size     number of events stored
 *  - capacity allocated array length
 */
typedef struct {
    Event *events;
    int size;
    int capacity;
} EventList;


/* ------------------------------------------------------------
 * Function Prototypes
 * ------------------------------------------------------------
 */

/*
 * Initializes an EventList by allocating the initial array.
 * Must be called before use.
 */
void init_event_list(EventList *list);

/*
 * Frees all memory used by the EventList.
 * Must be called before program termination.
 */
void free_event_list(EventList *list);

/*
 * Adds an event to the list.
 * Automatically grows the list if capacity is reached.
 *
 * Returns:
 *   0  on success
 *  -1  on allocation failure
 */
int add_event(EventList *list, Event e);

/*
 * Deletes an event by name.
 * Performs a linear search and then shifts remaining elements.
 *
 * Returns:
 *   0  if the event was successfully deleted
 *  -1  if not found
 */
int delete_event(EventList *list, const char *name);

/*
 * Prints a single event in a clean, standardized format.
 */
void print_event(const Event *e);

/*
 * Prints all events in the list.
 */
void list_events(const EventList *list);

#endif // EVENT_H

