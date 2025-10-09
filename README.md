# Comprehensive CPU Scheduling Simulator with Analytics

A complete implementation of major CPU scheduling algorithms with visual Gantt charts and performance analytics for Operating Systems coursework.

## 🚀 Quick Start

### Build and Run Comprehensive Tests
```bash
make                    # Build the project
make test-all          # Run comprehensive test suite (all scenarios)
make test-basic        # Run basic scenario with all algorithms
```

### Run Individual Algorithms
```bash
./executables/scheduler -a fcfs -f tests/data/basic_scenario.txt                    # First Come First Serve
./executables/scheduler -a sjf -f tests/data/basic_scenario.txt                     # Shortest Job First  
./executables/scheduler -a priority -f tests/data/basic_scenario.txt                # Priority Scheduling
./executables/scheduler -a rr -t 2 -f tests/data/basic_scenario.txt                 # Round Robin (time quantum = 2)
```

### Test Different Scenarios
```bash
make test-workload     # High workload scenario
make test-starvation   # Priority starvation test  
make test-custom FILE=tests/data/convoy_effect.txt  # Custom scenario
```

## 📊 Project Structure

```
os-scheduling-algorithms/
├── algos/                        # Algorithm implementations
│   ├── main.c                   # Entry point and command-line parsing
│   ├── scheduler.h              # Header with data structures and function prototypes
│   ├── fcfs.c                   # First Come First Serve implementation
│   ├── sjf.c                    # Shortest Job First implementation  
│   ├── priority.c               # Priority Scheduling implementation
│   ├── round_robin.c            # Round Robin implementation
│   ├── gantt_chart.c            # Gantt chart visualization
│   ├── analytics.c              # Performance metrics calculation
│   └── file_reader.c            # Test data file parsing
├── executables/                  # Compiled objects and executables
│   ├── *.o                      # Object files
│   └── scheduler                # Main executable
├── run/                         # Execution scripts
│   ├── run_all_algorithms.sh    # Legacy script (basic scenario only)
│   └── run_all_tests.sh         # Comprehensive test runner
├── tests/                        # Testing framework
│   ├── data/                    # Test scenario files
│   │   ├── basic_scenario.txt          # Standard mixed workload
│   │   ├── high_workload.txt           # Heavy CPU usage test
│   │   ├── short_burst.txt             # Many quick processes
│   │   ├── starvation_test.txt         # Priority starvation test
│   │   ├── convoy_effect.txt           # Convoy effect demonstration
│   │   └── round_robin_optimal.txt     # Round Robin optimal case
│   ├── results/                 # Test output and reports (generated)
│   └── scenarios/               # Future: Complex test scenarios
├── .gitignore                   # Git ignore rules
├── Makefile                     # Enhanced build configuration
└── README.md                    # This documentation
```

## 🌳 Execution Tree & Program Flow

### High-Level Architecture
```
main()
├── Command Line Parsing (getopt: -a algorithm, -t time_quantum, -f test_file)
├── Test Data Loading (algos/file_reader.c)
│   ├── load_processes_from_file()
│   ├── Input validation and parsing
│   └── Process display formatting
├── Algorithm Selection & Execution
│   ├── fcfs_scheduling()
│   ├── sjf_scheduling()  
│   ├── priority_scheduling()
│   └── round_robin_scheduling()
├── Gantt Chart Generation
└── Analytics Calculation
```

### Detailed Execution Flow

#### 1. **Program Entry Point (`main.c`)**
```c
main(argc, argv[])
├── Parse command line arguments (-a algorithm, -t time_quantum, -f test_file)
├── Validate required parameters (algorithm and test file)
├── Load process data from test file:
│   ├── algos/file_reader.c: load_processes_from_file()
│   ├── Parse format: ProcessID ArrivalTime BurstTime Priority
│   ├── Validate input ranges and data integrity
│   ├── Display loaded process set in formatted table
│   └── Show test scenario description from file comments
├── Initialize Gantt chart storage (array of 1000 entries for large tests)
├── Route to appropriate scheduling algorithm
├── Generate Gantt chart visualization
└── Calculate and display performance analytics
```

#### 2. **Scheduling Algorithm Execution**

Each algorithm follows this pattern:
```
algorithm_scheduling(processes, num_processes, gantt_chart, gantt_size)
├── Initialize algorithm-specific variables
├── Process scheduling loop:
│   ├── Select next process based on algorithm criteria
│   ├── Execute process (update Gantt chart)
│   ├── Update process state
│   └── Continue until all processes complete
└── Return populated Gantt chart
```

**Algorithm-Specific Logic:**

- **FCFS (`fcfs.c`)**:
  ```
  ├── Sort processes by arrival time
  └── Execute processes in arrival order (non-preemptive)
  ```

- **SJF (`sjf.c`)**:
  ```
  ├── At each decision point, find shortest available job
  ├── Execute complete job (non-preemptive)
  └── Mark as completed and continue
  ```

- **Priority (`priority.c`)**:
  ```
  ├── At each decision point, find highest priority available job
  ├── Execute complete job (non-preemptive)  
  └── Mark as completed and continue
  ```

- **Round Robin (`round_robin.c`)**:
  ```
  ├── Maintain remaining time for each process
  ├── Execute each process for time_quantum or remaining time
  ├── Rotate to next available process (preemptive)
  └── Continue until all processes have 0 remaining time
  ```

#### 3. **Gantt Chart Generation (`gantt_chart.c`)**
```
plot_gantt_chart(gantt_chart, gantt_size)
├── Print process execution timeline:
│   │ P1 │ P2 │ P3 │ P4 │ P5 │
├── Print time markers below
└── Visual representation of scheduling decisions
```

#### 4. **Analytics Calculation (`analytics.c`)**
```
calculate_analytics(processes, num_processes, gantt_chart, gantt_size)
├── For each process:
│   ├── Find completion time from Gantt chart
│   ├── Calculate Turnaround Time = Completion - Arrival
│   ├── Calculate Waiting Time = Turnaround - Burst
│   └── Accumulate totals
├── Calculate CPU Utilization = (Total Burst Time / Total Time) × 100
└── Display averages and utilization
```

## 🔧 Data Structures

### Core Structures
```c
// Process Control Block
typedef struct {
    char process_id[10];    // Process identifier (P1, P2, etc.)
    int arrival_time;       // When process arrives in ready queue
    int burst_time;         // CPU time required
    int priority;           // Priority value (lower = higher priority)
    int remaining_time;     // For preemptive algorithms
} Process;

// Gantt Chart Entry
typedef struct {
    char process_id[10];    // Which process is executing
    int start_time;         // Execution start time
    int end_time;           // Execution end time  
} GanttChartEntry;
```

## 📈 Performance Metrics

The simulator calculates three key performance indicators:

1. **Average Waiting Time**: Time spent in ready queue before execution
2. **Average Turnaround Time**: Total time from arrival to completion
3. **CPU Utilization**: Percentage of time CPU is actively executing processes

### Metric Calculations
```
Turnaround Time = Completion Time - Arrival Time
Waiting Time = Turnaround Time - Burst Time
CPU Utilization = (Total Burst Time / Total Execution Time) × 100%
```

## 🔄 Algorithm Comparison

| Algorithm | Type | Key Characteristic | Best For |
|-----------|------|-------------------|----------|
| **FCFS** | Non-preemptive | Order of arrival | Simple batch systems |
| **SJF** | Non-preemptive | Shortest job first | Minimizing average waiting time |
| **Priority** | Non-preemptive | Priority-based | Systems with job priorities |
| **Round Robin** | Preemptive | Time quantum rotation | Interactive systems |

## 🛠️ Build System

### Makefile Targets
```bash
make              # Build all object files and create scheduler executable (default)
make all          # Same as 'make'
make clean        # Remove all build artifacts 
make rebuild      # Clean and build from scratch
make run-all      # Build and run all algorithms with comparison
make run-fcfs     # Build and run FCFS algorithm only
make run-sjf      # Build and run SJF algorithm only  
make run-priority # Build and run Priority algorithm only
make run-rr       # Build and run Round Robin algorithm only
make debug        # Build with debug symbols and information
make release      # Build optimized release version
make install      # Install scheduler to system PATH
make tree         # Show project file structure
make info         # Show build configuration details
make help         # Display all available targets
```

### Compilation Dependencies
```
executables/scheduler: executables/*.o files from algos/*.c
├── executables/main.o: algos/main.c algos/scheduler.h
├── executables/fcfs.o: algos/fcfs.c algos/scheduler.h
├── executables/sjf.o: algos/sjf.c algos/scheduler.h
├── executables/priority.o: algos/priority.c algos/scheduler.h
├── executables/round_robin.o: algos/round_robin.c algos/scheduler.h
├── executables/gantt_chart.o: algos/gantt_chart.c algos/scheduler.h
├── executables/analytics.o: algos/analytics.c algos/scheduler.h
└── executables/file_reader.o: algos/file_reader.c algos/scheduler.h
```

## 📋 Sample Output

When running `make run-all`, you'll see output similar to:

```
======================================================================
        COMPREHENSIVE CPU SCHEDULING SIMULATOR
======================================================================

Current Process Set:
  P1: Arrival=0, Burst=10, Priority=3
  P2: Arrival=1, Burst=1,  Priority=1
  P3: Arrival=2, Burst=2,  Priority=4
  P4: Arrival=3, Burst=1,  Priority=5
  P5: Arrival=4, Burst=5,  Priority=2

===============================================
Running: First Come First Serve
===============================================

Gantt Chart:
| P1 | P2 | P3 | P4 | P5 |
0    10    11    13    14    19

Analytics:
  Average Waiting Time: 7.00
  Average Turnaround Time: 10.80
  CPU Utilization: 100.00%

[Similar output for SJF, Priority, and Round Robin...]
```

## 🎯 Learning Objectives

This simulator demonstrates:

1. **CPU Scheduling Concepts**: Implementation of major scheduling algorithms
2. **Process Management**: Process control blocks, state transitions
3. **Performance Analysis**: Quantitative comparison of scheduling policies  
4. **Data Structures**: Efficient process queues and timeline management
5. **C Programming**: Modular design, dynamic memory, command-line processing

## 🔍 Algorithm Details

### First Come First Serve (FCFS)
- **Strategy**: Execute processes in order of arrival
- **Advantages**: Simple, fair, no starvation
- **Disadvantages**: Can cause convoy effect with long processes

### Shortest Job First (SJF)  
- **Strategy**: Always execute the process with shortest burst time
- **Advantages**: Minimizes average waiting time
- **Disadvantages**: Can cause starvation of long processes

### Priority Scheduling
- **Strategy**: Execute highest priority process first
- **Advantages**: Important processes get preference
- **Disadvantages**: Low priority processes may starve

### Round Robin (RR)
- **Strategy**: Each process gets equal time slice in rotation
- **Advantages**: Fair sharing, good for interactive systems
- **Disadvantages**: Higher overhead due to context switching

## 📚 Usage Examples

### Testing Different Time Quantums (Round Robin)
```bash
./executables/scheduler -a rr -t 1 -f tests/data/basic_scenario.txt    # Time quantum = 1
./executables/scheduler -a rr -t 3 -f tests/data/basic_scenario.txt    # Time quantum = 3
./executables/scheduler -a rr -t 5 -f tests/data/basic_scenario.txt    # Time quantum = 5
```

### Automated Testing
```bash
# Run comprehensive test suite (recommended)
make test-all

# Run specific scenario tests
make test-basic          # Basic scenario with all algorithms
make test-workload       # High workload scenario
make test-starvation     # Priority starvation test

# Test custom data file
make test-custom FILE=tests/data/convoy_effect.txt

# Legacy compatibility (basic scenario only)
make run-all
```

## 🧪 Comprehensive Testing Framework

### Test Scenarios Available

| Scenario File | Description | Key Features |
|---------------|-------------|--------------|
| `basic_scenario.txt` | Standard mixed workload | Balanced arrival times, burst times, and priorities |
| `high_workload.txt` | Heavy CPU usage test | 10 processes with high burst times |
| `short_burst.txt` | Many quick processes | 10 processes with 1-3 time unit bursts |
| `starvation_test.txt` | Priority starvation | Low priority processes with high priority arrivals |
| `convoy_effect.txt` | Convoy effect demo | Long process followed by short ones |
| `round_robin_optimal.txt` | RR optimal case | Processes that benefit from time slicing |

### Test Data Format

Test files use a simple text format:
```
# Comments start with # and describe the scenario
# Format: ProcessID ArrivalTime BurstTime Priority
P1 0 10 3
P2 1 1 1
P3 2 2 4
```

### Test Results and Analysis

The comprehensive test suite (`make test-all`) generates:

1. **Individual Result Files**: `tests/results/{algorithm}_{scenario}_results.txt`
   - Complete execution trace with Gantt charts
   - Detailed performance metrics
   - Process loading information

2. **Comparison Reports**: `tests/results/{scenario}_comparison.txt`
   - Side-by-side algorithm performance
   - Best algorithm identification for each metric
   - Performance analysis summary

### Creating Custom Test Scenarios

1. Create a new `.txt` file in `tests/data/`
2. Follow the format: `ProcessID ArrivalTime BurstTime Priority`
3. Add descriptive comments starting with `#`
4. Run with: `make test-custom FILE=your_test_file.txt`

### Performance Insights from Test Results

- **SJF** typically achieves the lowest average waiting time
- **Round Robin** excels at fairness and preventing starvation
- **FCFS** performs well with sequential arrival patterns
- **Priority** scheduling shows effectiveness with mixed priority workloads
- **CPU Utilization** varies significantly with context switching overhead

## 🏗️ Project Organization Benefits

The new structured layout provides several advantages:

### 🔧 **Maintainability**
- **Separation of Concerns**: Source code, build artifacts, and scripts are clearly separated
- **Clean Working Directory**: No clutter from object files and executables in the root
- **Version Control**: `.gitignore` properly excludes build artifacts

### 🚀 **Development Workflow**
- **Enhanced Makefile**: Multiple targets for different development needs
- **Easy Testing**: Individual algorithm runners and comprehensive comparison
- **Debug Support**: Built-in debug and release build configurations

### 📦 **Scalability**
- **Modular Structure**: Easy to add new algorithms, tests, or documentation
- **Future Extensions**: Reserved directories for tests, examples, and docs
- **Professional Layout**: Industry-standard project organization

## 🤝 Contributing

To extend this simulator with the new structure:

1. **Add New Algorithms**: 
   - Create new file in `algos/` directory
   - Add function prototype to `algos/scheduler.h`
   - Update `algos/main.c` routing logic
   - Makefile will automatically detect and compile new source files

2. **Create New Test Scenarios**: 
   - Add test files to `tests/data/` directory
   - Follow the established format: `ProcessID ArrivalTime BurstTime Priority`
   - Include descriptive comments for scenario explanation

3. **Enhance Analytics**: Add new metrics in `algos/analytics.c`

4. **Improve Visualization**: Enhance `algos/gantt_chart.c` for better output formatting

5. **Extend Testing Framework**: 
   - Add new test scenarios to `run/run_all_tests.sh`
   - Create specialized test runners for specific use cases
   - Add automated performance regression testing

## 📄 License

This project is created for educational purposes as part of Operating Systems coursework.

---

**Author**: Rick  
**Course**: Operating Systems  
**Assignment**: CPU Scheduling Algorithms Implementation