# Test Cases

Run these tests manually and record the actual outcome.

| ID | Test | Expected result |
|---|---|---|
| T1 | Start application | Main GUI opens |
| T2 | Click Load Demo Data | 8 courses are shown |
| T3 | Click Generate Timetable | A timetable is displayed |
| T4 | Click Validate | PASS for the generated plan |
| T5 | Click Export CSV | `timetable.csv` is created |
| T6 | Set a room capacity below a course's enrolment in source and rebuild | That course is not assigned to that room |
| T7 | Give two courses the same faculty and group | They must not share the same slot |
| T8 | Increase course count within MAX_COURSES | Program remains within array bounds |

Record compiler version, machine details, exact input size, runtime, and output file when reporting benchmark results.
