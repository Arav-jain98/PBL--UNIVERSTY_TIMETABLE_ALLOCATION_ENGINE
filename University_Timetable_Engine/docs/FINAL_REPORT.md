# FINAL PROJECT REPORT
## University Timetable and Classroom Allocation Engine

**Course:** Design and Analysis of Algorithms  
**Implementation language:** C11  
**GUI:** Native Win32 API from C  
**Project duration:** Four development weeks

## Abstract
This project develops a C-based graphical prototype for university course and classroom scheduling. It represents courses and classrooms using C structures, constructs a timetable with a greedy first-feasible strategy, orders courses using Merge Sort, validates room capacity and simultaneous resource conflicts, and exports the generated timetable to CSV. The application is intended as an educational DAA product demonstrating how algorithm design connects to a practical resource-allocation problem.

The current deliverable is a functional prototype, not a production university scheduling system and not a complete implementation of every algorithm in the original specification. The included records are synthetic demonstration data. Public real-world benchmark sources are identified for a future parser and evaluation.

## 1. Introduction
Manual university timetabling must coordinate courses, instructors, student groups, rooms, and time periods. A valid schedule must not place the same instructor, room, or student group in two classes at the same time, and each room must have enough seats. This project models a subset of these constraints and creates an initial feasible schedule where possible.

## 2. Problem statement
Given a set of courses, rooms, and weekly time slots, assign each course to one room and one slot while satisfying:
1. Room capacity is at least course enrolment.
2. A room is not used by two courses in the same slot.
3. A faculty member is not assigned to two courses in the same slot.
4. A student group is not assigned to two courses in the same slot.

The current prototype assumes one-hour periods and does not model faculty availability, equipment, room features, or consecutive multi-period reservations.

## 3. Objectives
- Represent scheduling entities using typed C structures.
- Build a Windows GUI using the Win32 API in C.
- Apply Merge Sort to prioritize larger classes.
- Construct a feasible schedule using a greedy first-fit strategy.
- Validate hard constraints.
- Export schedule records to CSV.
- Document complexity, testing, limitations, and next steps.

## 4. Data and provenance
The built-in demonstration data contains eight courses and three rooms. These values are synthetic and were created only to test the application. They must not be presented as real university records.

Authentic benchmark sources for subsequent evaluation:
- ITC-2007 curriculum-based course timetabling: https://www.eeecs.qub.ac.uk/itc2007/curriculmcourse/course_curriculm_index.htm . The competition page describes real-world instances from the University of Udine.
- UniTime university course timetabling benchmark datasets: https://www.unitime.org/uct_datasets.php . The page provides Purdue course-timetabling benchmark instances.

The current executable does not parse those benchmark formats. A future import adapter must read one selected format and map its course, curriculum, room, period, and constraint fields. The report must be updated with the exact instance name, version, downloaded date, licence/terms, and record counts after that integration.

## 5. System design
### 5.1 Data structures
`Course`: course ID, course name, faculty ID, student group, student count, duration.  
`Room`: room ID, room name, capacity.  
`Slot`: slot ID, day index, period index.  
`Assignment`: indexes of the assigned course, room, and slot.

The application stores the current dataset in fixed-size arrays in RAM. It does not use a database or persistent course storage. Exported timetable output is written to `timetable.csv`.

### 5.2 GUI modules
- Load Demo Data
- View Courses
- Generate Timetable
- Validate
- Export CSV
- About

### 5.3 Scheduling workflow
1. Load demonstration course and room records.
2. Create five weekdays with six one-hour periods per day.
3. Sort courses by descending enrolment using Merge Sort.
4. For each course, scan available slots and rooms.
5. Reject rooms with insufficient capacity.
6. Reject assignments causing same-slot faculty, room, or student-group conflicts.
7. Commit the first feasible assignment.
8. Display the generated assignments and validation result.

## 6. Algorithms and analysis
### 6.1 Merge Sort
Used to order courses by descending enrolment so larger classes are considered first. Divide-and-conquer recurrence: T(n)=2T(n/2)+O(n), giving O(n log n) time. Auxiliary space is O(n).

### 6.2 Greedy first-feasible scheduling
For each course in the sorted order, the algorithm accepts the first room-slot pair satisfying the implemented hard constraints. This is a heuristic: it is simple and fast but does not guarantee that the maximum number of courses will be scheduled or that the resulting schedule is globally optimal.

A coarse worst-case bound for the current nested scan is O(C*T*R*A), where C is the number of courses, T the number of slots, R the number of rooms, and A the number of assignments already placed. Since A is at most C, a coarse bound is O(C^2*T*R).

### 6.3 Constraint validation
The validator checks each assignment against later assignments for simultaneous room, faculty, and group conflicts and checks room capacity. Its pairwise comparison cost is O(C^2) for C scheduled courses.

### 6.4 Other algorithms in the original specification
The original brief also lists Quick Sort, binary search variants, activity selection, interval partitioning, divide-and-conquer examples, Huffman coding, shortest paths, MST algorithms, dynamic programming, backtracking, branch-and-bound, max flow, bipartite matching, Chinese Remainder Theorem, and string matching. They are **not all implemented in this GUI build**. They should be delivered as separate, tested C modules with their own inputs, outputs, complexity analysis, and tests before claiming completion.

Suggested mapping:
- Activity selection / interval partitioning: selecting compatible sessions and estimating room requirements.
- Dijkstra: shortest path between campus buildings.
- Prim / Kruskal: campus network or infrastructure spanning-tree demonstration.
- Knapsack: selecting equipment or resource packages under a budget/capacity.
- LCS / KMP / Rabin-Karp / finite automaton: searching and comparing course descriptions or event logs.
- Bipartite matching: assigning eligible teaching assistants to tutorial groups.
- Max flow: capacity flow through a resource-allocation network.
- Backtracking / branch and bound / TSP: small exact optimization demonstrations.

## 7. Testing plan
The following tests should be run and recorded with actual results:
- T1: Load demo data; verify 8 courses and 3 rooms appear.
- T2: Generate timetable; record scheduled count.
- T3: Validate; expected status PASS for generated plan.
- T4: Export CSV; verify header and one row per scheduled course.
- T5: Capacity shock; reduce all room capacities below at least one course enrolment and verify that course remains unassigned.
- T6: Resource conflict; create two courses with the same faculty and group and confirm they are not placed in the same slot.
- T7: Stress test; increase dataset sizes within array limits and record runtime.

Do not insert fabricated runtime, memory, or success figures. Record actual measurements from the compiled program.

## 8. Demonstration scenarios
**Normal:** use included demo data and generate a schedule.  
**Constraint shock:** edit a room capacity or duplicate a faculty/group conflict, rebuild, and show unassigned courses or later slots.  
**Large data:** scale course/room/slot records within configured array limits and measure runtime. The current fixed arrays limit the test size; document the exact sizes used.

## 9. Limitations
- Synthetic demonstration data only.
- No automatic import of ITC-2007 / UniTime formats yet.
- No permanent database or CSV course loader.
- One-hour fixed periods; duration is not enforced across consecutive periods.
- Faculty availability and room equipment are not modeled.
- Greedy placement may leave courses unassigned even when a different ordering could find a better solution.
- Not all algorithms from the original specification are implemented in this executable.
- Windows-only GUI due to Win32 API.

## 10. Future work
1. Add a CSV parser for course and room input.
2. Add a real benchmark adapter for a selected ITC-2007 or UniTime instance.
3. Model multi-period durations and faculty availability.
4. Add Quick Sort, binary-search variants, activity selection, and interval partitioning as tested modules.
5. Add backtracking as an alternative scheduler and compare it with greedy scheduling.
6. Add benchmark logging for runtime, memory, scheduled courses, and room utilization.
7. Expand unit and regression tests.
8. Add graph, DP, flow, matching, and string-matching modules required by the course rubric.
9. Port the GUI to GTK if cross-platform support is required.

## 11. Conclusion
The delivered application demonstrates a working C GUI and a basic constraint-aware greedy timetable constructor. It provides a concrete base for further DAA development. Its results should be described within the stated assumptions and limitations. The next major engineering step is importing a documented real benchmark instance and comparing greedy scheduling against a stronger search-based method.

## References
1. International Timetabling Competition 2007, Curriculum-based Course Timetabling: https://www.eeecs.qub.ac.uk/itc2007/curriculmcourse/course_curriculm_index.htm
2. UniTime, University Course Timetabling Benchmark Datasets: https://www.unitime.org/uct_datasets.php
3. Di Gaspero, McCollum, and Schaerf, ITC-2007 Curriculum-based Course Timetabling technical report.
