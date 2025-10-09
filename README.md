# CPU Scheduling Algorithms

This project implements different CPU scheduling algorithms for an Operating Systems course.

## Algorithms Implemented

- **FCFS** (First Come First Serve)
- **SJF** (Shortest Job First)  
- **Priority Scheduling**
- **Round Robin**

## Getting Started - Step by Step

### Step 1: Clone the Repository
```bash
git clone <repository-url>
cd os-scheduling-algorithms
```

### Step 2: Switch to Development Branch
```bash
git checkout dev
```

### Step 3: Build the Project
```bash
make clean    # Clean any existing files
make          # Build the project
```

### Step 4: Run Individual Algorithms
```bash
# First Come First Serve
./executables/scheduler fcfs tests/basic_scenario.txt

# Shortest Job First
./executables/scheduler sjf tests/basic_scenario.txt

# Priority Scheduling
./executables/scheduler priority tests/basic_scenario.txt

# Round Robin (with time quantum 2)
./executables/scheduler rr tests/basic_scenario.txt 2
```

### Step 5: Run All Tests at Once
```bash
# Run all algorithms with basic scenario
make test

# OR run comprehensive test script
./run/simple_test.sh
```

## Project Structure

```
os-scheduling-algorithms/
├── algos/              # Algorithm source code
├── tests/              # Test data files  
├── executables/        # Compiled binary files
├── run/               # Test scripts
└── README.md          # This file
```

## Understanding the Output

When you run any algorithm, you'll see:

```
Loaded 5 processes
Process  Arrival  Burst  Priority
P1       0        10     3
P2       1        1      1

Algorithm: fcfs
Gantt Chart:
| P1  | P2  | P3  | P4  | P5  |
0     10    11    13    14    19    

Results:
  Average Waiting Time    : 7.60
  Average Turnaround Time : 11.40
  CPU Utilization         : 100.00%
```

## Available Test Files

| File | Description |
|------|-------------|
| `tests/basic_scenario.txt` | Basic mixed workload |
| `tests/high_workload.txt` | Heavy CPU usage test |
| `tests/short_burst.txt` | Many quick processes |
| `tests/starvation_test.txt` | Priority starvation demo |
| `tests/convoy_effect.txt` | Convoy effect demo |
| `tests/round_robin_optimal.txt` | Round Robin optimal case |

## Test File Format

Create your own test files using this format:
```
# Comments start with #
ProcessID ArrivalTime BurstTime Priority
P1 0 10 3
P2 1 1 1
P3 2 2 4
```

## Troubleshooting

**Problem: "scheduler not found"**
- Solution: Run `make` to build the project first

**Problem: Permission denied**  
- Solution: Run `chmod +x run/simple_test.sh`

**Problem: Cannot open file**
- Solution: Check if test file exists in `tests/` directory

## Commands Reference

```bash
make                    # Build project
make clean             # Remove compiled files  
make test              # Run basic tests
./run/simple_test.sh   # Run all algorithms comparison
```

## Sample Output with Separators

When you run `./run/simple_test.sh`, you'll see output like this:

```
Testing CPU Scheduling Algorithms

FCFS:
[Process data and results]
_________________________________________________________________________________________
SJF:
[Process data and results]
_________________________________________________________________________________________
Priority:
[Process data and results]
_________________________________________________________________________________________
Round Robin:
[Process data and results]
_________________________________________________________________________________________
```

This makes it easy to compare different algorithms side by side!