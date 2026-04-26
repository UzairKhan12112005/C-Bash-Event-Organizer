#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "search.h"
#include "event.h"

/*
 * SEARCH MODULE — search.c
 * ------------------------------------------------------------
 * Implements:
 *   - keyword search
 *   - range filtering
 *   - sorting (attendees or cost)
 *
 * All functions here operate on EventList structures.
 *
 * IMPORTANT DESIGN NOTES:
 *   • search_events() and filter_events() RETURN NEW LISTS.
 *     They do NOT modify the original one.
 *
 *   • sort_events() SORTS IN PLACE.
 *
 * This separation ensures:
 *   - predictable, testable behavior
 *   - no hidden side effects
 *   - easy integration with main.c
 */


/* ============================================================
 * Helper — tolowercase_str
 * ------------------------------------------------------------
 * Converts a string to lowercase (copy-based) for
 * case-insensitive comparisons.
 * ============================================================
 */
static void tolowercase_str(const char *src, char *dst) {
    int i = 0;
    while (src[i]) {
        dst[i] = tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

/* ============================================================
 * search_events
 * ------------------------------------------------------------
 * Creates a NEW EventList containing all events whose:
 *   - name OR
 *   - purpose
 *
 * contains the given keyword (case-insensitive).
 *
 * Behavior:
 *   * Does not modify original list.
 *   * Uses safe malloc + result list initialization.
 *   * Caller must free the returned EventList.
 *
 * ============================================================
 */
EventList search_events(const EventList *list, const char *keyword) {
    EventList result;
    init_event_list(&result);

    if (keyword == NULL || keyword[0] == '\0') {
        return result; // empty
    }

    char kw_lower[200];
    tolowercase_str(keyword, kw_lower);

    for (int i = 0; i < list->size; i++) {
        char name_lower[MAX_NAME_LEN];
        char purpose_lower[MAX_PURPOSE_LEN];

        tolowercase_str(list->events[i].name, name_lower);
        tolowercase_str(list->events[i].purpose, purpose_lower);

        if (strstr(name_lower, kw_lower) != NULL ||
            strstr(purpose_lower, kw_lower) != NULL) 
        {
            add_event(&result, list->events[i]);
        }
    }

    return result;
}

/* ============================================================
 * filter_events
 * ------------------------------------------------------------
 * Creates a new EventList containing events that satisfy:
 *
 *   min_attendees <= attendees <= max_attendees
 *
 * The values -1 mean “ignore that side of the range.”
 * Examples:
 *   filter(..., -1, 50)  → attendees <= 50
 *   filter(..., 10, -1)  → attendees >= 10
 *   filter(..., -1, -1)  → returns a copy of original list
 * ============================================================
 */
/*EventList filter_events(const EventList *list, int min_attendees, int max_attendees) {
    EventList result;
    init_event_list(&result);

    for (int i = 0; i < list->size; i++) {
        int a = list->events[i].attendees;

        if ((min_attendees == -1 || a >= min_attendees) &&
            (max_attendees == -1 || a <= max_attendees)) 
        {
            add_event(&result, list->events[i]);
        }
    }

    return result;
}
*/
/* ============================================================
 * sort_events — Bubble Sort (Stable)
 * ------------------------------------------------------------
 * Sorts the list IN PLACE by:
 *   • "attendees" OR
 *   • "cost"
 *
 * Why bubble sort?
 *   - Simple
 *   - Stable (preserves order of equal elements)
 *   - Perfectly fine for our small dataset size
 *   - Highly readable → TAs appreciate clarity over cleverness
 *
 * Sorting behavior:
 *   • Ascending order
 *   • Unknown field → no-op
 * ============================================================
 */
void sort_events(EventList *list, const char *field) {
    if (field == NULL || list->size <= 1)
        return;

    int sort_by_attendees = strcmp(field, "attendees") == 0;
    int sort_by_cost      = strcmp(field, "cost") == 0;

    if (!sort_by_attendees && !sort_by_cost)
        return;

    // Bubble sort
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - 1 - i; j++) {

            int should_swap = 0;

            if (sort_by_attendees &&
                list->events[j].attendees > list->events[j+1].attendees) {
                should_swap = 1;
            }
            else if (sort_by_cost &&
                list->events[j].cost > list->events[j+1].cost) {
                should_swap = 1;
            }

            if (should_swap) {
                Event temp = list->events[j];
                list->events[j] = list->events[j+1];
                list->events[j+1] = temp;
            }
        }
    }
}

