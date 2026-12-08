# Elevator Scheduling Simulator (C++)

Compares two elevator strategies on the same passenger requests:
- **FCFS** - serves requests strictly in arrival order.
- **SCAN** - sweeps in one direction serving every stop, reverses at the last pending stop.

Reports total distance, total time, average/maximum wait and average trip time.

## Team
| Member | Name | Reg. No. | GitHub |
|---|---|---|---|
| 1 | Abdul Nafay | 09-131262-003 | nafay679 |
| 2 | Zainab Bibi | 09-131262-091 | Zainab-7800 |

## Work division
- **Member 1:** `io.h`, `io.cpp` (input, validation, file loading, demo data, request table), `main.cpp` (menu), `requests.txt`
- **Member 2:** `scheduler.h`, `scheduler.cpp` (FCFS, SCAN, statistics), `report.h`, `report.cpp` (comparison output, saving report)
- **Shared:** `types.h` (agree on it first), README, project report

## Build and run
```
g++ -std=c++11 -Wall -Wextra -o elevator main.cpp io.cpp scheduler.cpp report.cpp
./elevator          # Windows: elevator.exe
```

## Request file format (`requests.txt`)
First number = floors, then one request per line: `arrivalTime fromFloor toFloor`

## C++ concepts used
Structures (`Request`, `Elevator`, `Result`), arrays (request list), pointers (pointer traversal and passing structs by pointer), functions, loops, conditionals, file handling.