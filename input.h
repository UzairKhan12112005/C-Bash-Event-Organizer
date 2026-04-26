#ifndef INPUT_H
#define INPUT_H

#include "event.h"

/*
 * INPUT MODULE (input.h)
 * --------------------------------------
 * Defines:
 *   - All valid command identifiers (enum Command)
 *   - ParsedInput struct for holding parsed CLI arguments
 *   - Prototypes for parse_arguments() and print_help()
 *
 * NOTE:
 *   This is the interface between main.c and input.c.
 *   It ensures both files agree on how commands and arguments
 *   are represented.
 */

/**
 * All supported commands that the CLI recognizes.
 * ParsedInput.cmd will always be set to one of these.
 */
typedef enum {
    CMD_NONE = 0,   // invalid / unknown command
    CMD_ADD,
    CMD_DELETE,
    CMD_LIST,
    CMD_SEARCH,
    CMD_FILTER,
    CMD_SORT,
    CMD_REPORT,
    CMD_IMPORT,
    CMD_EXPORT,
    CMD_HELP
} Command;

/**
 * ParsedInput — data structure holding all arguments
 * extracted from the command line.
 *
 * Each field corresponds to possible flags or values.
 * Fields not relevant to the command remain empty/zero.
 */
typedef struct {
    Command cmd;           // which command the user specified

    Event   event_data;    // used for add/delete commands

    char keyword[128];     // for --search <keyword>

    int  min_attendees;    // for --filter --min
    int  max_attendees;    // for --filter --max

    char sort_field[64];   // for --sort

    char filename[256];    // for import/export
} ParsedInput;

/* Parse raw CLI arguments into a structured result */
ParsedInput parse_arguments(int argc, char *argv[]);

/* Prints the help screen (required by test suite) */
void print_help(void);

#endif

