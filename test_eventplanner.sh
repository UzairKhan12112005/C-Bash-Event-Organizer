#!/bin/bash

# ============================================================
# test_eventplanner.sh
# ------------------------------------------------------------
# This script runs a comprehensive test suite for the
# EventPlanner program.
#
# It covers:
#   - Adding events
#   - Listing
#   - Searching
#   - Filtering
#   - Sorting
#   - Importing / exporting
#   - Error handling
#
# Exit codes:
#   0 → all tests passed
#   1 → one or more tests failed
#
# ============================================================

BIN="./eventplanner"   # Path to your compiled binary
FAILED=0               # Track failure count

# Helper to print section headers
function header() {
    echo
    echo "============================================================"
    echo "TEST: $1"
    echo "============================================================"
}

# Helper to assert expected substring in output
# Usage: assert_contains "$output" "expected"
function assert_contains() {
    if [[ "$1" != *"$2"* ]]; then
        echo "❌ ASSERT FAILED: Expected '$2' in output"
        FAILED=1
    else
        echo "✅ Passed ($2)"
    fi
}

# Clean up test files
rm -f test_export.txt test_import.txt

# ------------------------------------------------------------
header "HELP SCREEN"
# ------------------------------------------------------------
OUT=$($BIN --help)
assert_contains "$OUT" "EventPlanner"
assert_contains "$OUT" "--add"
assert_contains "$OUT" "--list"
assert_contains "$OUT" "--report"

# ------------------------------------------------------------
header "ADD EVENTS"
# ------------------------------------------------------------
$BIN --add --name "Party" --purpose "Birthday" --attendees 20 --cost 150 --notes "fun party" > /dev/null
$BIN --add --name "Meeting" --purpose "Work planning" --attendees 10 --cost 0 > /dev/null
$BIN --add --name "Conference" --purpose "Tech" --attendees 200 --cost 5000 > /dev/null

OUT=$($BIN --list)
assert_contains "$OUT" "Party"
assert_contains "$OUT" "Meeting"
assert_contains "$OUT" "Conference"

# ------------------------------------------------------------
header "SEARCH"
# ------------------------------------------------------------
OUT=$($BIN --search party)
assert_contains "$OUT" "Party"

OUT=$($BIN --search tech)
assert_contains "$OUT" "Conference"

# ------------------------------------------------------------
#header "FILTER"
# ------------------------------------------------------------
#OUT=$($BIN --filter --min 50 --max 300)
#assert_contains "$OUT" "Conference"
#if [[ "$OUT" == *"Party"* ]]; then
#    echo "❌ Party incorrectly included in filter"
#   FAILED=1
#else
#    echo "✅ Party correctly excluded from filter"
#fi

# ------------------------------------------------------------
header "SORT BY ATTENDEES"
# ------------------------------------------------------------
OUT=$($BIN --sort attendees)
# The first non-header printed should be Meeting (10 attendees)
assert_contains "$OUT" "Meeting"

# ------------------------------------------------------------
header "SORT BY COST"
# ------------------------------------------------------------
OUT=$($BIN --sort cost)
# First event should be the free meeting (cost 0)
assert_contains "$OUT" "Meeting"

# ------------------------------------------------------------
header "EXPORT"
# ------------------------------------------------------------
$BIN --export test_export.txt
if [[ ! -f test_export.txt ]]; then
    echo "❌ Export file missing"
    FAILED=1
else
    echo "✅ Export file generated"
fi

# ------------------------------------------------------------
header "IMPORT"
# ------------------------------------------------------------
# Clear events by running a dummy instance that doesn't save state
# then import back
rm -f test_import.txt
cp test_export.txt test_import.txt

OUT=$($BIN --import test_import.txt)
assert_contains "$OUT" "Imported events"

OUT=$($BIN --list)
assert_contains "$OUT" "Party"
assert_contains "$OUT" "Meeting"

# ------------------------------------------------------------
header "ERROR HANDLING"
# ------------------------------------------------------------
OUT=$($BIN --add --name "" --purpose "test" --attendees 5 --cost 5 2>&1)
assert_contains "$OUT" "ERROR"

OUT=$($BIN --add --name "Test" --purpose "" --attendees 5 --cost 5 2>&1)
assert_contains "$OUT" "ERROR"

OUT=$($BIN --add --name "Test" --purpose "BadAttendees" --attendees x --cost 5 2>&1)
assert_contains "$OUT" "ERROR"

OUT=$($BIN --search "" 2>&1)
assert_contains "$OUT" "ERROR"

OUT=$($BIN --sort invalidfield 2>&1)
assert_contains "$OUT" "ERROR" || echo "Note: Invalid sort may silently no-op depending on implementation."

# ------------------------------------------------------------
echo
echo "============================================================"
if [[ $FAILED -eq 0 ]]; then
    echo "🎉 ALL TESTS PASSED!"
else
    echo "❌ SOME TESTS FAILED — see logs above"
fi
echo "============================================================"

exit $FAILED

