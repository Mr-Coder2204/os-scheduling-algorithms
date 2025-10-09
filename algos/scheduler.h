#ifndef SCHEDULER_H
#define SCHEDULER_H

// Process structure - holds info about each process
typedef struct {
    char id[10];    // process name like P1, P2
    int arr;        // arrival time
    int burst;      // burst time (CPU time needed)
    int prio;       // priority (lower number = higher priority)
    int rem;        // remaining time (for round robin)
} Process;

// Gantt chart entry - represents one execution block
typedef struct {
    char id[10];    // which process is running
    int start;      // start time
    int end;        // end time
} Gantt;

// Algorithm functions
void fcfs(Process *p, int n, Gantt *g, int *size);      // First Come First Serve
void sjf(Process *p, int n, Gantt *g, int *size);       // Shortest Job First
void priority(Process *p, int n, Gantt *g, int *size);  // Priority Scheduling
void rr(Process *p, int n, int q, Gantt *g, int *size); // Round Robin

#endif