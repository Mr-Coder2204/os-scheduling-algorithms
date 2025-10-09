# CPU Scheduling Algorithms

This project implements different CPU scheduling algorithms for an Operating Systems course.

## Algorithms Implemented

- FCFS (First Come First Serve)
- SJF (Shortest Job First)
- Priority Scheduling 
- Round Robin

## Project Structure

- `algos/` - Algorithm implementations
- `tests/data/` - Test data files
- `executables/` - Compiled files
- `run/` - Test scripts

## How to Build

```
make
```

## How to Run

```
./executables/scheduler algorithm filename [quantum]
```

Examples:
```
./executables/scheduler fcfs tests/basic_scenario.txt
./executables/scheduler sjf tests/basic_scenario.txt
./executables/scheduler priority tests/basic_scenario.txt
./executables/scheduler rr tests/basic_scenario.txt 2
```

## Sample Output

```
Loaded 5 processes
Process  Arrival  Burst  Priority
P1       0        10     3
P2       1        1      1
P3       2        2      4
P4       3        1      5
P5       4        5      2

Algorithm: fcfs
Gantt Chart:
| P1 | P2 | P3 | P4 | P5 |
0   10  11  13  14  19  

Results:
  Average Waiting Time    : 7.60
  Average Turnaround Time : 11.40
  CPU Utilization         : 100.00%
```

## Test Data Format

Test files should contain process data in this format:
```
# Comments start with #
ProcessID ArrivalTime BurstTime Priority
P1 0 10 3
P2 1 1 1
P3 2 2 4
```

## Available Test Files

- `tests/basic_scenario.txt` - Basic test case
- `tests/high_workload.txt` - High CPU usage test
- `tests/short_burst.txt` - Quick processes test
- `tests/starvation_test.txt` - Priority starvation test
- `tests/convoy_effect.txt` - Convoy effect test
- `tests/round_robin_optimal.txt` - Round Robin optimal case

## Run Tests

```
make test
```

This runs all algorithms with the basic test case for comparison.