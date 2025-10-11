# Comprehensive CPU Scheduling Simulator with Analytics

A complete CPU scheduling simulator that implements multiple scheduling algorithms with detailed analytics and performance metrics.

## Features

### Implemented Scheduling Algorithms
- **FCFS (First Come First Served)** - Processes are executed in the order they arrive
- **SJF (Shortest Job First)** - Process with shortest burst time is executed first
- **Priority Scheduling** - Process with highest priority (lowest number) is executed first
- **Round Robin (RR)** - Processes are executed in time slices with configurable quantum
- **SRTF (Shortest Remaining Time First)** - Preemptive version of SJF

### Analytics and Metrics
- Average Turnaround Time
- Average Waiting Time
- Average Response Time
- CPU Utilization Percentage
- Throughput (processes per unit time)
- Gantt Chart visualization
- Detailed process execution timeline

### Interactive Features
- User-friendly menu system
- Process input validation
- Real-time algorithm comparison
- Comprehensive output formatting

## Compilation and Usage

### Prerequisites
- GCC compiler
- Make utility

### Compilation
```bash
make
```

### Running the Simulator
```bash
make run
# or
./cpu_scheduler
```

### Clean Build Files
```bash
make clean
```

## Usage Guide

### 1. Adding Processes
- Select option 1 from the main menu
- Enter the number of processes
- For each process, provide:
  - Process name
  - Arrival time
  - Burst time
  - Priority (lower number = higher priority)

### 2. Running Algorithms
- **FCFS**: Select option 2
- **SJF**: Select option 3
- **Priority**: Select option 4
- **Round Robin**: Select option 5 (enter time quantum when prompted)
- **SRTF**: Select option 6

### 3. Viewing Results
Each algorithm execution provides:
- Gantt chart showing process execution timeline
- Individual process metrics (completion time, turnaround time, waiting time)
- Performance analytics summary

## Example Usage

### Sample Process Set
```
Process 1: P1, Arrival: 0, Burst: 5, Priority: 1
Process 2: P2, Arrival: 1, Burst: 3, Priority: 2
Process 3: P3, Arrival: 2, Burst: 8, Priority: 3
Process 4: P4, Arrival: 3, Burst: 6, Priority: 4
```

### Expected Output Format
```
=== Gantt Chart ===
| P1 | P2 | P3 | P4 |
0    5    8    16   22

=== Process Results ===
PID  Name            Arrival      Burst       Completion   Turnaround  Waiting    
--------------------------------------------------------------------
1    P1              0           5           5            5           0          
2    P2              1           3           8            7           4          
3    P3              2           8           16           14          6          
4    P4              3           6           22           19          13         

=== Performance Analytics ===
Average Turnaround Time: 11.25
Average Waiting Time: 5.75
Average Response Time: 0.00
CPU Utilization: 100.00%
Throughput: 0.18 processes per unit time
```

## Algorithm Characteristics

### FCFS (First Come First Served)
- **Advantages**: Simple, fair, no starvation
- **Disadvantages**: Poor average waiting time, not optimal for short processes
- **Best for**: Batch systems, simple environments

### SJF (Shortest Job First)
- **Advantages**: Optimal average waiting time
- **Disadvantages**: Starvation of long processes, requires burst time knowledge
- **Best for**: Batch systems where burst times are known

### Priority Scheduling
- **Advantages**: Flexible, can handle different process types
- **Disadvantages**: Starvation of low-priority processes
- **Best for**: Real-time systems, multi-user environments

### Round Robin
- **Advantages**: Fair, no starvation, good response time
- **Disadvantages**: Performance depends on quantum size
- **Best for**: Time-sharing systems, interactive applications

### SRTF (Shortest Remaining Time First)
- **Advantages**: Optimal average waiting time, preemptive
- **Disadvantages**: Complex implementation, context switching overhead
- **Best for**: Systems where response time is critical

## Performance Analysis

The simulator provides comprehensive analytics to help understand algorithm performance:

- **Turnaround Time**: Total time from process arrival to completion
- **Waiting Time**: Time spent waiting in ready queue
- **Response Time**: Time from arrival to first CPU allocation
- **CPU Utilization**: Percentage of CPU time used for actual processing
- **Throughput**: Number of processes completed per unit time

## File Structure

```
os-scheduling-algorithms/
├── cpu_scheduler.c      # Main simulator implementation
├── Makefile            # Build configuration
├── example_data.txt    # Sample process data
└── README.md          # This documentation
```

## Technical Details

### Data Structures
- **Process**: Contains all process attributes and metrics
- **Analytics**: Stores performance calculations
- **Gantt Chart**: Visual representation of process execution

### Key Functions
- `fcfs_scheduling()`: Implements FCFS algorithm
- `sjf_scheduling()`: Implements SJF algorithm
- `priority_scheduling()`: Implements priority scheduling
- `round_robin_scheduling()`: Implements RR with configurable quantum
- `srtf_scheduling()`: Implements SRTF algorithm
- `calculate_analytics()`: Computes performance metrics
- `display_gantt_chart()`: Shows execution timeline

## Contributing

This simulator is designed for educational purposes and can be extended with:
- Additional scheduling algorithms (Multilevel Queue, Multilevel Feedback Queue)
- More sophisticated analytics
- GUI interface
- Process arrival patterns simulation
- Advanced visualization features

## License

This project is open source and available for educational use.