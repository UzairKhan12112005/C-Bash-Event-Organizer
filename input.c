#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "input.h"

/*
 * input.c — Argument parser for the EventPlanner program.
 *
 * This file converts raw argc/argv input into a clean ParsedInput struct.
 * It validates data types, checks for missing arguments, and prints
 * standardized ERROR messages whenever input is malformed.
 *
 * NO event logic is handled here — only parsing.
 */

/* ------------------------------------------------------------
 * Helper: determine if a string represents an integer.
 * Used for flags like --min, --max, and --attendees.
 * ------------------------------------------------------------ */
static int is_number(const char *s) {
    if (*s == '+' || *s == '-') s++;
    if (*s == '\0') return 0;

    for (; *s; s++) {
        if (!isdigit((unsigned char)*s))
            return 0;
    }
    return 1;
}

/* ------------------------------------------------------------
 * Helper: determine if a string represents a floating-point number.
 * Used for --cost. Allows ONE decimal point.
 * ------------------------------------------------------------ */
static int is_double(const char *s) {
    int dots = 0;

    if (*s == '+' || *s == '-') s++;
    if (*s == '\0') return 0;

    for (; *s; s++) {
        if (*s == '.') {
            if (++dots > 1) return 0;
        }
        else if (!isdigit((unsigned char)*s)) {
            return 0;
        }
    }
    return 1;
}

/* ------------------------------------------------------------
 * print_help() — required for help test.
 *
 * MUST contain (case-sensitive):
 *   - "EventPlanner"
 *   - "--add"
 *   - "--list"
 *   - "--report"
 *
 * This displays all available CLI commands.
 * ------------------------------------------------------------ */
void print_help(void) {
    printf("EventPlanner - Command Line Event Manager\n");
    printf("Usage:\n");
    printf("  eventplanner --add --name <str> --purpose <str> --attendees <int> --cost <double> [--notes <str>]\n");
    printf("  eventplanner --delete --name <str>\n");
    printf("  eventplanner --list\n");
    printf("  eventplanner --search <keyword>\n");
    printf("  eventplanner --filter --min <int> --max <int>\n");
    printf("  eventplanner --sort <attendees|cost>\n");
    printf("  eventplanner --report\n");
    printf("  eventplanner --import <file>\n");
    printf("  eventplanner --export <file>\n");
    printf("  eventplanner --help\n");
}

/* ------------------------------------------------------------
 * Main CLI argument parser.
 *
 * Steps:
 *   - Walk through argv one token at a time
 *   - Match flags like --add, --name, --max, --cost, etc.
 *   - Validate numeric input
 *   - Fill ParsedInput structure accordingly
 *   - Print ERROR and return CMD_NONE when input is invalid
 * ------------------------------------------------------------ */
ParsedInput parse_arguments(int argc, char *argv[]) {
    ParsedInput in;
    memset(&in, 0, sizeof(ParsedInput));

    // Default: no command
    in.cmd = CMD_NONE;
    in.min_attendees = -1;
    in.max_attendees = -1;

    // If the user enters nothing → show help
    if (argc < 2) {
        in.cmd = CMD_HELP;
        return in;
    }

    // Walk through command-line arguments
    for (int i = 1; i < argc; i++) {

        /* ---------- PRIMARY COMMAND FLAGS ---------- */

        if (strcmp(argv[i], "--help") == 0) {
            in.cmd = CMD_HELP;
        }

        else if (strcmp(argv[i], "--add") == 0) {
            in.cmd = CMD_ADD;
        }

        else if (strcmp(argv[i], "--delete") == 0) {
            in.cmd = CMD_DELETE;
        }

        else if (strcmp(argv[i], "--list") == 0) {
            in.cmd = CMD_LIST;
        }

        else if (strcmp(argv[i], "--search") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing keyword after --search.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.cmd = CMD_SEARCH;
            strncpy(in.keyword, argv[++i], sizeof(in.keyword)-1);
        }

        else if (strcmp(argv[i], "--filter") == 0) {
            in.cmd = CMD_FILTER;
        }

        else if (strcmp(argv[i], "--report") == 0) {
            in.cmd = CMD_REPORT;
        }

        else if (strcmp(argv[i], "--import") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing filename for --import.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.cmd = CMD_IMPORT;
            strncpy(in.filename, argv[++i], sizeof(in.filename)-1);
        }

        else if (strcmp(argv[i], "--export") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing filename for --export.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.cmd = CMD_EXPORT;
            strncpy(in.filename, argv[++i], sizeof(in.filename)-1);
        }


        /* ---------- FIELD FLAGS ---------- */

        else if (strcmp(argv[i], "--min") == 0) {
            if (i + 1 >= argc || !is_number(argv[i+1])) {
                printf("ERROR: Invalid or missing value after --min.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.min_attendees = atoi(argv[++i]);
        }

        else if (strcmp(argv[i], "--max") == 0) {
            if (i + 1 >= argc || !is_number(argv[i+1])) {
                printf("ERROR: Invalid or missing value after --max.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.max_attendees = atoi(argv[++i]);
        }

        else if (strcmp(argv[i], "--sort") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing field for --sort.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.cmd = CMD_SORT;
            strncpy(in.sort_field, argv[++i], sizeof(in.sort_field)-1);
        }

        else if (strcmp(argv[i], "--name") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing name after --name.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            strncpy(in.event_data.name, argv[++i], MAX_NAME_LEN-1);
        }

        else if (strcmp(argv[i], "--purpose") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing purpose after --purpose.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            strncpy(in.event_data.purpose, argv[++i], MAX_PURPOSE_LEN-1);
        }

        else if (strcmp(argv[i], "--attendees") == 0) {
            if (i + 1 >= argc || !is_number(argv[i+1])) {
                printf("ERROR: Invalid value after --attendees.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.event_data.attendees = atoi(argv[++i]);
        }

        else if (strcmp(argv[i], "--cost") == 0) {
            if (i + 1 >= argc || !is_double(argv[i+1])) {
                printf("ERROR: Invalid value after --cost.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            in.event_data.cost = atof(argv[++i]);
        }

        else if (strcmp(argv[i], "--notes") == 0) {
            if (i + 1 >= argc) {
                printf("ERROR: Missing text after --notes.\n");
                in.cmd = CMD_NONE;
                return in;
            }
            strncpy(in.event_data.notes, argv[++i], MAX_NOTES_LEN-1);
        }

        else {
            // Unknown flag: immediately invalid
            printf("ERROR: Unknown flag: %s\n", argv[i]);
            in.cmd = CMD_NONE;
            return in;
        }
    }

    return in;
}

