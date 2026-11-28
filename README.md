# OS Practical Programs

Every C file compiles and runs on its own. For example:

```sh
gcc -std=c11 -Wall -Wextra cpu/round_robin.c -o rr
./rr
```

| Lab assignment | Folder | Programs |
|---|---|---|
| 2. CPU scheduling | `cpu/` | FCFS, non-preemptive SJF, preemptive SJF (SRTF), non-preemptive priority, preemptive priority, Round Robin |
| 3. Banker's algorithm | `bankers/` | Set A Need matrix, Set B safety and resource request |
| 4. Demand paging | `paging/` | FIFO, LRU, Optimal, MFU, MRU, Second Chance, LFU |

## CPU scheduling

Enter the process count and, for Round Robin, the time quantum. Then enter the arrival time and first burst for each process. The priority programs also take a priority number on each process row. Smaller priority numbers run first.

The CPU programs follow the notebook's combined-time model: `BT = BT1 + 2 + BT2`. The second burst is randomly generated from 1 to 6. The 2-unit I/O time is included in BT, so it does not create a separate blocked interval in this model.

Each program prints a Gantt chart, a process table, and the average waiting and turnaround times. The SJF non-preemptive program uses bubble sort and checks which processes have arrived before choosing one. The preemptive SJF and priority traces show one dispatch per time unit.

Round Robin practice input:

```text
3 2
0 5
1 3
2 1
```

## Banker's algorithm

Set A uses the matrices from the lab book. Enter `3 3 2` for Available.

Set B follows the lab book's seven-option menu. This sample uses the lab book's matrices with Available `3 3 2` and a request of `1 0 2` by P1:

```text
5 3
1
0 1 0
2 0 0
3 0 2
2 1 1
0 0 2
2
7 5 3
3 2 2
9 0 2
2 2 2
4 3 3
3
4
3 3 2
5
6
1 1 0 2
7
```

Expected result: the request is granted and the safe sequence is P1 P3 P4 P0 P2.

## Page replacement

Enter the number of memory frames, such as `3`. Each file uses the reference string from its set in the lab book. It prints the frames after each reference and the total number of faults. MFU and LFU count references since a page entered its current frame, with ties resolved by the earliest load time. Second Chance gives a frame a second chance after a hit.

## Disk scheduling — Assignment 6

The `disk/` folder has FCFS and SSTF (Set A), SCAN and C-SCAN (Set B), and the FCFS/SSTF/SCAN/LOOK comparison (Set C). Compile each file separately. SSTF selects the higher cylinder on equal distances to match the PDF sample.
