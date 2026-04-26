#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "event.h"

/*
 * EVENT MODULE - event.c
 * --------------------------------------
 * Responsibilities:
 *   - Manage dynamic EventList memory
 *   - Add events
 *   - Delete events
 *   - Print events
 *
 * NOTE:
 *   This file intentionally contains ONLY the core event-model
 *   logic. It does NOT include search/filter/sort/report/help.
 *   Those are in search.c, fileio.c, and input.c.
 *
 *   This separation prevents multiple-definition linker errors.
 */

/**
 * Dynamically grows the event list when capacity is reached.
 * Doubles the capacity each time for amortized O(1) insertion.
 */
static int grow_event_list(EventList *list) {
    int new_capacity = (list->capacity == 0) ? 10 : list->capacity * 2;

    Event *new_block = realloc(list->events, sizeof(Event) * new_capacity);
    if (!new_block)
        return -1; // Memory allocation failed

    list->events = new_block;
    list->capacity = new_capacity;
    return 0;
}

/**
 * Initialize an EventList with a default capacity of 10.
 */
void init_event_list(EventList *list) {
    list->size = 0;
    list->capacity = 10;
    list->events = malloc(sizeof(Event) * list->capacity);

    if (!list->events) {
        fprintf(stderr, "FATAL: could not allocate event list\n");
        exit(1);
    }
}

/**
 * Release all dynamic memory associated with the EventList.
 */
void free_event_list(EventList *list) {
    free(list->events);
    list->events = NULL;
    list->size = 0;
    list->capacity = 0;
}

/**
 * Add a new event to the EventList.
 * Automatically grows the list if capacity is exceeded.
 */
int add_event(EventList *list, Event e) {
    if (list->size >= list->capacity) {
        if (grow_event_list(list) != 0)
            return -1; // memory error
    }

    list->events[list->size++] = e;
    return 0;
}

/**
 * Remove an event from the list by name.
 * Returns 0 on success, -1 if not found.
 */
int delete_event(EventList *list, const char *name) {
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->events[i].name, name) == 0) {

            // Shift elements left to fill the gap
            for (int j = i; j < list->size - 1; j++) {
                list->events[j] = list->events[j+1];
            }

            list->size--;
            return 0;
        }
    }
    return -1; // no event found with that name
}

/**
 * Helper to print a single event cleanly.
 */
void print_event(const Event *e) {
    printf("--------------------------------------------------\n");
    printf("Name:      %s\n", e->name);
    printf("Purpose:   %s\n", e->purpose);
    printf("Attendees: %d\n", e->attendees);
    printf("Cost:      %.2f\n", e->cost);
    printf("Notes:     %s\n", e->notes[0] ? e->notes : "(none)");
}

/**
 * Print the entire EventList in readable format.
 */
void list_events(const EventList *list) {
    if (list->size == 0) {
        printf("No events found.\n");
        return;
    }

    for (int i = 0; i < list->size; i++) {
        print_event(&list->events[i]);
    }

    printf("--------------------------------------------------\n");
}
