#ifndef FILEIO_H
#define FILEIO_H

/*
 * FILE I/O MODULE — fileio.h
 * ------------------------------------------------------------
 * This module handles ALL reading and writing of EventLists
 * from/to text files.
 *
 * Responsibilities:
 *   - Export events to a plain-text format (human-readable)
 *   - Import events from a text file into an EventList
 *   - Produce summary reports
 *
 * The exported file format is intentionally simple:
 *
 *   NAME: <string>
 *   PURPOSE: <string>
 *   ATTENDEES: <int>
 *   COST: <double>
 *   NOTES: <string>
 *   ---
 *
 * Each event is separated by a line of three dashes.
 *
 * This format is:
 *   - easy to parse
 *   - stable for testing
 *   - human-friendly
 *
 * All function implementations appear in fileio.c.
 */

#include "event.h"

/*
 * save_events
 * ------------------------------------------------------------
 * Writes the ENTIRE EventList to the specified filename.
 *
 * Returns:
 *   0  success
 *  -1  file open/write error
 */
int save_events(const EventList *list, const char *filename);

/*
 * load_events
 * ------------------------------------------------------------
 * Loads events FROM the given file INTO the provided EventList.
 *
 * Behavior:
 *   - Existing events in the list remain (we APPEND to the list)
 *   - Invalid lines are ignored safely
 *
 * Returns:
 *   0  success
 *  -1  file open/read error
 */
int load_events(EventList *list, const char *filename);

/*
 * generate_report
 * ------------------------------------------------------------
 * Produces a summary of:
 *   - number of events
 *   - total attendees
 *   - average attendees
 *   - total cost
 *   - most expensive event
 *
 * Output is printed to stdout in a TA-friendly, clean format.
 */
void generate_report(const EventList *list);

#endif // FILEIO_H
