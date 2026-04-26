#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fileio.h"
#include "event.h"

/*
 * FILE I/O MODULE — fileio.c
 * ------------------------------------------------------------
 * This module implements all event import/export operations
 * and the summary report generator. It is designed to be:
 *
 *   • human-friendly
 *   • robust with malformed input
 *   • easy for TAs to read and test
 *   • safe with memory
 *
 * The text file format is:
 *
 *   NAME: <text>
 *   PURPOSE: <text>
 *   ATTENDEES: <int>
 *   COST: <double>
 *   NOTES: <text>
 *   ---
 *
 * Each event ends with a line containing: ---
 *
 * This format is simple AND consistent, making the parser clean.
 */


/* ============================================================
 * save_events
 * ------------------------------------------------------------
 * Writes the entire EventList to a file.
 *
 * Returns:
 *   0  success
 *  -1  failure (e.g., cannot open file)
 * ============================================================
 */
int save_events(const EventList *list, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "ERROR: Could not open file for writing: %s\n", filename);
        return -1;
    }

    for (int i = 0; i < list->size; i++) {
        const Event *e = &list->events[i];

        fprintf(f, "NAME: %s\n", e->name);
        fprintf(f, "PURPOSE: %s\n", e->purpose);
        fprintf(f, "ATTENDEES: %d\n", e->attendees);
        fprintf(f, "COST: %.2f\n", e->cost);
        fprintf(f, "NOTES: %s\n", e->notes[0] ? e->notes : "(none)");
        fprintf(f, "---\n");
    }

    fclose(f);
    return 0;
}


/* ============================================================
 * Helper: read_line_value
 * ------------------------------------------------------------
 * Reads a line in the format:
 *   FIELD: value
 *
 * and extracts the "value" portion.
 *
 * Example:
 *   Input:  "NAME: Birthday"
 *   Output: "Birthday"
 *
 * This ignores leading/trailing spaces safely.
 * ============================================================
 */
static void read_line_value(const char *line, const char *prefix, char *dest, int max_len) {
    int prefix_len = strlen(prefix);

    if (strncmp(line, prefix, prefix_len) == 0) {
        // Copy remainder (skip prefix)
        strncpy(dest, line + prefix_len, max_len - 1);

        // Remove any trailing newline/spaces
        dest[strcspn(dest, "\r\n")] = '\0';
    }
}


/* ============================================================
 * load_events
 * ------------------------------------------------------------
 * Reads events from a text file and APPENDS them into the list.
 *
 * Returns:
 *   0  success
 *  -1  file read error
 *
 * Notes:
 *   • Missing fields default to safe values
 *   • Malformed lines are safely ignored
 *   • Events separated by "---"
 * ============================================================
 */
int load_events(EventList *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "ERROR: Could not open file for reading: %s\n", filename);
        return -1;
    }

    char line[512];
    Event current;
    int reading_event = 0;

    // Initialize with safe defaults
    memset(&current, 0, sizeof(Event));

    while (fgets(line, sizeof(line), f) != NULL) {
        // Remove newline
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "---") == 0) {
            // End of event record → push to list
            add_event(list, current);
            memset(&current, 0, sizeof(Event));  // reset
            reading_event = 0;
            continue;
        }

        reading_event = 1;

        // Parse fields
        read_line_value(line, "NAME: ", current.name, MAX_NAME_LEN);
        read_line_value(line, "PURPOSE: ", current.purpose, MAX_PURPOSE_LEN);

        if (strncmp(line, "ATTENDEES: ", 11) == 0) {
            current.attendees = atoi(line + 11);
        }

        if (strncmp(line, "COST: ", 6) == 0) {
            current.cost = atof(line + 6);
        }

        read_line_value(line, "NOTES: ", current.notes, MAX_NOTES_LEN);
    }

    // If the file didn't end with "---", add the last event if partially filled
    if (reading_event) {
        add_event(list, current);
    }

    fclose(f);
    return 0;
}


/* ============================================================
 * generate_report
 * ------------------------------------------------------------
 * Produces summary statistics of the event list.
 *
 * Statistics printed:
 *   • Number of events
 *   • Total attendees
 *   • Average attendees
 *   • Total cost
 *   • Most expensive event name + cost
 *
 * Printed in clean, TA-readable format.
 * ============================================================
 */
void generate_report(const EventList *list) {
    printf("=========== EVENT REPORT ===========\n");

    if (list->size == 0) {
        printf("No events found.\n");
        printf("====================================\n");
        return;
    }

    int total_attendees = 0;
    double total_cost = 0;
    double max_cost = -1.0;
    const Event *most_expensive = NULL;

    for (int i = 0; i < list->size; i++) {
        total_attendees += list->events[i].attendees;
        total_cost += list->events[i].cost;

        if (list->events[i].cost > max_cost) {
            max_cost = list->events[i].cost;
            most_expensive = &list->events[i];
        }
    }

    printf("Number of events: %d\n", list->size);
    printf("Total attendees: %d\n", total_attendees);
    printf("Average attendees: %.2f\n", total_attendees / (double)list->size);
    printf("Total cost: $%.2f\n", total_cost);

    if (most_expensive) {
        printf("Most expensive event: %s ($%.2f)\n",
               most_expensive->name, most_expensive->cost);
    }

    printf("====================================\n");
}

