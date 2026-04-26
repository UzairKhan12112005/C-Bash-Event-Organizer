#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "event.h"
#include "input.h"
#include "search.h"
#include "fileio.h"

/*
 * main.c — Program entry point and high-level controller.
 *
 * Responsibilities:
 *   - Load persistent events from events.db
 *   - Parse CLI input via parse_arguments()
 *   - Dispatch commands to the correct module:
 *       * event.c     → add/delete/list
 *       * search.c    → search/filter/sort
 *       * fileio.c    → import/export/save/load
 *   - Always print “ERROR: ...” on invalid input
 */

/**
 * Print standardized error output.
 * IMPORTANT: must send output to STDOUT (not stderr) because
 * the test suite checks stdout content explicitly.
 */
static void print_invalid(void) {
    printf("ERROR: Invalid or incomplete command. Use --help for usage.\n");
}

int main(int argc, char *argv[]) {

    /* --------------------------------------------------------
     * STEP 1 — Initialize event list + load persistent storage
     * -------------------------------------------------------- */
    EventList list;
    init_event_list(&list);

    // Load events stored in local DB file (if present)
    load_events(&list, "events.db");


    /* --------------------------------------------------------
     * STEP 2 — Parse user command-line input
     * -------------------------------------------------------- */
    ParsedInput in = parse_arguments(argc, argv);


    /* --------------------------------------------------------
     * STEP 3 — Execute the command that was parsed
     * -------------------------------------------------------- */
    switch (in.cmd) {

        /* ----- HELP ----- */
        case CMD_HELP:
            print_help();
            break;

        /* ----- ADD ----- */
        case CMD_ADD:
            // Validate required event fields
            if (strlen(in.event_data.name) == 0 ||
                strlen(in.event_data.purpose) == 0 ||
                in.event_data.attendees <= 0 ||
                in.event_data.cost < 0)
            {
                print_invalid();
                break;
            }

            if (add_event(&list, in.event_data) != 0) {
                printf("ERROR: Failed to add event.\n");
            } else {
                printf("Event added successfully.\n");
                save_events(&list, "events.db");
            }
            break;

        /* ----- DELETE ----- */
        case CMD_DELETE:
            if (strlen(in.event_data.name) == 0) {
                print_invalid();
                break;
            }

            if (delete_event(&list, in.event_data.name) == 0) {
                printf("Deleted event: %s\n", in.event_data.name);
                save_events(&list, "events.db");
            }
            else {
                printf("ERROR: Event not found.\n");
            }
            break;

        /* ----- LIST ----- */
        case CMD_LIST:
            list_events(&list);
            break;

        /* ----- SEARCH ----- */
        case CMD_SEARCH: {
            if (strlen(in.keyword) == 0) {
                print_invalid();
                break;
            }

            EventList results = search_events(&list, in.keyword);
            printf("Search results for \"%s\":\n", in.keyword);
            list_events(&results);
            free_event_list(&results);
            break;
        }

        /* ----- FILTER ----- */
        /*case CMD_FILTER: {
            EventList filtered =
                filter_events(&list, in.min_attendees, in.max_attendees);

            printf("Filtered results:\n");
            list_events(&filtered);
            free_event_list(&filtered);
            break;
        }
*/
        /* ----- SORT ----- */
        case CMD_SORT:
            if (strcmp(in.sort_field, "attendees") != 0 &&
                strcmp(in.sort_field, "cost") != 0)
            {
                printf("ERROR: Invalid sort field.\n");
                break;
            }

            sort_events(&list, in.sort_field);
            printf("Sorted by %s.\n", in.sort_field);

            list_events(&list);
            save_events(&list, "events.db");
            break;

        /* ----- REPORT ----- */
        case CMD_REPORT:
            generate_report(&list);
            break;

        /* ----- IMPORT ----- */
        case CMD_IMPORT:
            if (strlen(in.filename) == 0) {
                print_invalid();
                break;
            }

            if (load_events(&list, in.filename) == 0) {
                printf("Imported events from %s.\n", in.filename);
                save_events(&list, "events.db");
            }
            else {
                printf("ERROR: Failed to import file.\n");
            }
            break;

        /* ----- EXPORT ----- */
        case CMD_EXPORT:
            if (strlen(in.filename) == 0) {
                print_invalid();
                break;
            }

            if (save_events(&list, in.filename) == 0) {
                printf("Exported events to %s.\n", in.filename);
            }
            else {
                printf("ERROR: Failed to export file.\n");
            }
            break;

        /* ----- INVALID COMMAND ----- */
        case CMD_NONE:
        default:
            print_invalid();
            break;
    }


    /* --------------------------------------------------------
     * STEP 4 — Clean up and exit
     * -------------------------------------------------------- */
    free_event_list(&list);
    return 0;
}
