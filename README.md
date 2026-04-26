EventPlanner is a simple command-line application written in C that lets users create, view, search, sort, filter, import, and export events.
It was built as part of the SE2 course team assignment and is fully modular, tested, and CI-integrated.

**How It Works**

The program stores events in memory using a dynamic list and automatically saves them to a file (events.db) so they persist between runs.
It supports several commands through flags, making it easy to manage event information directly from the terminal.

**Usage**

Run the program with one of the following flags:

--add       Add a new event  
--delete    Delete an event by name  
--list      Show all events  
--search    Search events by keyword  
--filter    Filter events by min/max attendees  
--sort      Sort events by attendees or cost  
--report    Generate summary statistics  
--import    Load events from a file  
--export    Save events to a file  
--help      Show help menu

Example
./eventplanner --add \
    --name Party \
    --purpose Celebration \
    --attendees 20 \
    --cost 150 \
    --notes "Bring snacks"

**Project Structure**

The program is divided into clean modules:
  + main.c – The controller that connects everything
  + input.c/h – Parses command-line flags
  + event.c/h – Stores events and manages the event list
  + search.c/h – Searching, sorting, filtering, reporting
  + fileio.c/h – Loading and saving event data
  + test_eventplanner.sh – Automated test suite
  + .github/workflows/ – CI pipeline that builds and tests on push

**Building**

If compiling manually:
  gcc -Wall -Wextra -std=c11 main.c event.c input.c search.c fileio.c -o eventplanner

**Testing**

Run the test suite:
  ./test_eventplanner.sh

**Continuous Integration**

GitHub Actions automatically:
  + compiles the program
  + runs all tests
  + uploads results
  + This ensures the code stays stable across updates.
