# Viva Preparation

**Q: Which language is used?**  
C11. The GUI uses the native Windows API called directly from C.

**Q: Is the demo dataset real?**  
No. The bundled demo records are synthetic examples. The report cites authentic ITC-2007 and UniTime benchmark sources for later integration.

**Q: Where is data stored?**  
The built-in records are held in fixed-size C arrays in RAM while the program runs. Export writes the generated timetable to a CSV file.

**Q: Which algorithms are implemented in this build?**  
Merge Sort, a greedy first-feasible scheduling heuristic, and constraint validation. The earlier Week 1 binary-search prototype is not part of this GUI executable.

**Q: Does greedy scheduling guarantee the optimal timetable?**  
No. It makes a locally feasible choice for each course. A different ordering or backtracking search may find a schedule with more courses or better quality.

**Q: What conflicts are checked?**  
At the same day and period, the program rejects reuse of a room, faculty member, or student group. It also checks room capacity.

**Q: What are the limitations?**  
The GUI is Windows-specific, the dataset is synthetic, the app assumes one-hour sessions, and it does not yet parse the real benchmark files.

**Q: What is the next algorithmic improvement?**  
Add a backtracking scheduler and compare it with greedy scheduling on the same benchmark instances.
