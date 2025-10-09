#ifndef SCHEDULER_H
#define SCHEDULER_H

// Process structure
typedef struct {
    char process_id[10];
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
} Process;

// Gantt chart entry
typedef struct {
    char process_id[10];
    int start_time;
    int end_time;
} GanttChartEntry;

// Function prototypes
void fcfs_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size);
void sjf_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size);
void priority_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size);
void round_robin_scheduling(Process *processes, int num_processes, int time_quantum, GanttChartEntry *gantt_chart, int *gantt_size);
void plot_gantt_chart(GanttChartEntry *gantt_chart, int gantt_size);
void calculate_analytics(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int gantt_size);

// File I/O functions
int load_processes_from_file(const char *filename, Process *processes, int max_processes);
void print_test_file_info(const char *filename);

#endif