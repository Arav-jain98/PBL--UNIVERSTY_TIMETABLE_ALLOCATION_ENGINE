# University Timetable & Classroom Allocation Engine (C)

## Important scope note
This is a working C11 Windows GUI prototype of the core product. It implements a greedy timetable constructor, Merge Sort ordering, room-capacity checks, faculty/room/student-group clash checks, and CSV timetable export. It is **not** a completed implementation of every algorithm listed in the original project brief. The algorithm inventory and future work are documented in `docs/FINAL_REPORT.md`.

## GUI and language
- Application logic: C11
- GUI: Native Windows API (Win32), called directly from C
- No C++, Python, Java, or web framework is used by the application.

## Build (Windows)
Install GCC/MinGW-w64 and make sure `gcc` is on PATH. From the project root:
```bash
gcc -std=c11 -Wall -Wextra -O2 -mwindows src/main.c -o timetable.exe -luser32 -lgdi32
```
Run `timetable.exe`.

Alternatively, if GNU Make is installed:
```bash
make
```

## GUI controls
- **Load Demo Data**: loads the small built-in illustrative dataset.
- **View Courses**: displays the course catalog.
- **Generate Timetable**: sorts courses by descending enrolment and places each into the first feasible room/time slot.
- **Validate**: checks room capacity and simultaneous faculty, room, and student-group clashes.
- **Export CSV**: writes `timetable.csv` in the program's current working directory.

## Data provenance
The included `*_demo.csv` files and built-in demo records are **synthetic examples**, not records from a real university. They are for demonstrating the software only.

For real benchmark research data, see the official ITC-2007 curriculum-based course timetabling page. It describes instances originating from the University of Udine:
https://www.eeecs.qub.ac.uk/itc2007/curriculmcourse/course_curriculm_index.htm

Another official benchmark collection is UniTime's Purdue course timetabling datasets:
https://www.unitime.org/uct_datasets.php

The present prototype does not yet parse the ITC-2007 or UniTime benchmark file formats. Do not describe the demo records as real data. A future data-import module should parse the selected benchmark format and map its constraints to the application's records.

## Current algorithm details
- Merge Sort: orders courses by descending student count before greedy placement. Time O(n log n), auxiliary space O(n).
- Greedy placement: for each course, scans time slots and rooms until it finds a feasible assignment. Worst-case simple bound O(C * T * R * A), where C courses, T slots, R rooms and A already assigned courses (conflict scan). A tighter bound depends on early exits and input.
- Validation: checks every assignment against later assignments, O(C^2) in the number of scheduled courses.
- Binary search and recursive binary search from the earlier Week 1 prototype are not included in this GUI executable. They should be added as separately tested library functions before claiming them in the final code inventory.

## Known limitations
- One-hour fixed periods; the `duration` field is stored but multi-period courses are not yet reserved across consecutive periods.
- No faculty availability input.
- The prototype does not perform backtracking or guarantee a complete timetable.
- No real benchmark parser or persistent database.
- Demo data is loaded from built-in C initializers; the CSV files are reference examples and are not automatically imported by this version.
- The scheduling objective is a simple first-feasible greedy rule, not a globally optimal solution.

## Easy day-wise timetable view
After generating the timetable, use the **View** dropdown to select **Whole Week, Monday, Tuesday, Wednesday, Thursday, or Friday**, then click **Open Timetable**. The dropdown only filters the display; it does not change the generated schedule.
