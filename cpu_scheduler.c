#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_PROCESSES 20
#define MAX_NAME_LENGTH 50

// Process structure
typedef struct {
    int pid;
    char name[MAX_NAME_LENGTH];
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
    bool completed;
    bool started;
} Process;

// Analytics structure
typedef struct {
    double avg_turnaround_time;
    double avg_waiting_time;
    double avg_response_time;
    double cpu_utilization;
    double throughput;
    int total_processes;
    int total_time;
} Analytics;

// Global variables
Process processes[MAX_PROCESSES];
int process_count = 0;
int current_time = 0;

// Function prototypes
void initialize_processes();
void add_process(int pid, char* name, int arrival, int burst, int priority);
void display_processes();
void reset_processes();
void calculate_analytics(Analytics* analytics);
void display_analytics(Analytics* analytics);
void display_gantt_chart(int* gantt_processes, int* gantt_times, int gantt_count);

// Scheduling algorithms
void fcfs_scheduling();
void sjf_scheduling();
void priority_scheduling();
void round_robin_scheduling(int quantum);
void srtf_scheduling(); // Shortest Remaining Time First

// Utility functions
int compare_arrival_time(const void* a, const void* b);
int compare_burst_time(const void* a, const void* b);
int compare_priority(const void* a, const void* b);
void sort_by_arrival_time();
void sort_by_burst_time();
void sort_by_priority();
Process* find_shortest_job(int current_time);
Process* find_highest_priority(int current_time);
bool all_processes_completed();

// Menu functions
void display_menu();
void run_simulation();
void get_user_input();

int main() {
    printf("=== Comprehensive CPU Scheduling Simulator with Analytics ===\n\n");
    
    while (1) {
        display_menu();
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                get_user_input();
                break;
            case 2:
                fcfs_scheduling();
                break;
            case 3:
                sjf_scheduling();
                break;
            case 4:
                priority_scheduling();
                break;
            case 5:
                {
                    int quantum;
                    printf("Enter time quantum for Round Robin: ");
                    scanf("%d", &quantum);
                    round_robin_scheduling(quantum);
                }
                break;
            case 6:
                srtf_scheduling();
                break;
            case 7:
                display_processes();
                break;
            case 8:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    }
    
    return 0;
}

void initialize_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].name[0] = '\0';
        processes[i].arrival_time = 0;
        processes[i].burst_time = 0;
        processes[i].priority = 0;
        processes[i].remaining_time = 0;
        processes[i].completion_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
        processes[i].response_time = 0;
        processes[i].completed = false;
        processes[i].started = false;
    }
    process_count = 0;
    current_time = 0;
}

void add_process(int pid, char* name, int arrival, int burst, int priority) {
    if (process_count >= MAX_PROCESSES) {
        printf("Maximum number of processes reached!\n");
        return;
    }
    
    processes[process_count].pid = pid;
    strcpy(processes[process_count].name, name);
    processes[process_count].arrival_time = arrival;
    processes[process_count].burst_time = burst;
    processes[process_count].priority = priority;
    processes[process_count].remaining_time = burst;
    processes[process_count].completed = false;
    processes[process_count].started = false;
    process_count++;
}

void display_processes() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== Process List ===\n");
    printf("%-5s %-15s %-12s %-10s %-8s\n", "PID", "Name", "Arrival", "Burst", "Priority");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-8d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].priority);
    }
    printf("\n");
}

void reset_processes() {
    for (int i = 0; i < process_count; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].completion_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
        processes[i].response_time = 0;
        processes[i].completed = false;
        processes[i].started = false;
    }
    current_time = 0;
}

void calculate_analytics(Analytics* analytics) {
    double total_turnaround = 0, total_waiting = 0, total_response = 0;
    int total_burst_time = 0;
    
    for (int i = 0; i < process_count; i++) {
        total_turnaround += processes[i].turnaround_time;
        total_waiting += processes[i].waiting_time;
        total_response += processes[i].response_time;
        total_burst_time += processes[i].burst_time;
    }
    
    analytics->avg_turnaround_time = total_turnaround / process_count;
    analytics->avg_waiting_time = total_waiting / process_count;
    analytics->avg_response_time = total_response / process_count;
    analytics->cpu_utilization = (double)total_burst_time / current_time * 100;
    analytics->throughput = (double)process_count / current_time;
    analytics->total_processes = process_count;
    analytics->total_time = current_time;
}

void display_analytics(Analytics* analytics) {
    printf("\n=== Performance Analytics ===\n");
    printf("Average Turnaround Time: %.2f\n", analytics->avg_turnaround_time);
    printf("Average Waiting Time: %.2f\n", analytics->avg_waiting_time);
    printf("Average Response Time: %.2f\n", analytics->avg_response_time);
    printf("CPU Utilization: %.2f%%\n", analytics->cpu_utilization);
    printf("Throughput: %.2f processes per unit time\n", analytics->throughput);
    printf("Total Processes: %d\n", analytics->total_processes);
    printf("Total Execution Time: %d\n", analytics->total_time);
    printf("\n");
}

void display_gantt_chart(int* gantt_processes, int* gantt_times, int gantt_count) {
    printf("\n=== Gantt Chart ===\n");
    
    // Print process names
    for (int i = 0; i < gantt_count; i++) {
        printf("| %s ", processes[gantt_processes[i]].name);
    }
    printf("|\n");
    
    // Print time markers
    printf("0");
    for (int i = 0; i < gantt_count; i++) {
        printf("    %d", gantt_times[i]);
    }
    printf("\n\n");
}

// Comparison functions for sorting
int compare_arrival_time(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->arrival_time - p2->arrival_time;
}

int compare_burst_time(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->burst_time - p2->burst_time;
}

int compare_priority(const void* a, const void* b) {
    Process* p1 = (Process*)a;
    Process* p2 = (Process*)b;
    return p1->priority - p2->priority;
}

void sort_by_arrival_time() {
    qsort(processes, process_count, sizeof(Process), compare_arrival_time);
}

void sort_by_burst_time() {
    qsort(processes, process_count, sizeof(Process), compare_burst_time);
}

void sort_by_priority() {
    qsort(processes, process_count, sizeof(Process), compare_priority);
}

Process* find_shortest_job(int current_time) {
    Process* shortest = NULL;
    int shortest_time = INT_MAX;
    
    for (int i = 0; i < process_count; i++) {
        if (!processes[i].completed && 
            processes[i].arrival_time <= current_time && 
            processes[i].remaining_time < shortest_time) {
            shortest = &processes[i];
            shortest_time = processes[i].remaining_time;
        }
    }
    return shortest;
}

Process* find_highest_priority(int current_time) {
    Process* highest = NULL;
    int highest_priority = INT_MAX;
    
    for (int i = 0; i < process_count; i++) {
        if (!processes[i].completed && 
            processes[i].arrival_time <= current_time && 
            processes[i].priority < highest_priority) {
            highest = &processes[i];
            highest_priority = processes[i].priority;
        }
    }
    return highest;
}

bool all_processes_completed() {
    for (int i = 0; i < process_count; i++) {
        if (!processes[i].completed) {
            return false;
        }
    }
    return true;
}

// FCFS Scheduling Algorithm
void fcfs_scheduling() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== FCFS (First Come First Served) Scheduling ===\n");
    reset_processes();
    
    sort_by_arrival_time();
    
    int gantt_processes[MAX_PROCESSES * 2];
    int gantt_times[MAX_PROCESSES * 2];
    int gantt_count = 0;
    
    current_time = 0;
    
    for (int i = 0; i < process_count; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        
        if (!processes[i].started) {
            processes[i].response_time = current_time - processes[i].arrival_time;
            processes[i].started = true;
        }
        
        gantt_processes[gantt_count] = i;
        gantt_times[gantt_count] = current_time;
        gantt_count++;
        
        current_time += processes[i].burst_time;
        processes[i].completion_time = current_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
        processes[i].completed = true;
        
        gantt_times[gantt_count] = current_time;
        gantt_count++;
    }
    
    display_gantt_chart(gantt_processes, gantt_times, gantt_count);
    
    printf("\n=== Process Results ===\n");
    printf("%-5s %-15s %-12s %-10s %-12s %-10s %-10s\n", 
           "PID", "Name", "Arrival", "Burst", "Completion", "Turnaround", "Waiting");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-12d %-10d %-10d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].completion_time, 
               processes[i].turnaround_time, 
               processes[i].waiting_time);
    }
    
    Analytics analytics;
    calculate_analytics(&analytics);
    display_analytics(&analytics);
}

// SJF Scheduling Algorithm
void sjf_scheduling() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== SJF (Shortest Job First) Scheduling ===\n");
    reset_processes();
    
    int gantt_processes[MAX_PROCESSES * 2];
    int gantt_times[MAX_PROCESSES * 2];
    int gantt_count = 0;
    
    current_time = 0;
    
    while (!all_processes_completed()) {
        Process* shortest = find_shortest_job(current_time);
        
        if (shortest == NULL) {
            current_time++;
            continue;
        }
        
        if (!shortest->started) {
            shortest->response_time = current_time - shortest->arrival_time;
            shortest->started = true;
        }
        
        gantt_processes[gantt_count] = shortest - processes;
        gantt_times[gantt_count] = current_time;
        gantt_count++;
        
        current_time += shortest->remaining_time;
        shortest->completion_time = current_time;
        shortest->turnaround_time = shortest->completion_time - shortest->arrival_time;
        shortest->waiting_time = shortest->turnaround_time - shortest->burst_time;
        shortest->completed = true;
        
        gantt_times[gantt_count] = current_time;
        gantt_count++;
    }
    
    display_gantt_chart(gantt_processes, gantt_times, gantt_count);
    
    printf("\n=== Process Results ===\n");
    printf("%-5s %-15s %-12s %-10s %-12s %-10s %-10s\n", 
           "PID", "Name", "Arrival", "Burst", "Completion", "Turnaround", "Waiting");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-12d %-10d %-10d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].completion_time, 
               processes[i].turnaround_time, 
               processes[i].waiting_time);
    }
    
    Analytics analytics;
    calculate_analytics(&analytics);
    display_analytics(&analytics);
}

// Priority Scheduling Algorithm
void priority_scheduling() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== Priority Scheduling ===\n");
    reset_processes();
    
    int gantt_processes[MAX_PROCESSES * 2];
    int gantt_times[MAX_PROCESSES * 2];
    int gantt_count = 0;
    
    current_time = 0;
    
    while (!all_processes_completed()) {
        Process* highest = find_highest_priority(current_time);
        
        if (highest == NULL) {
            current_time++;
            continue;
        }
        
        if (!highest->started) {
            highest->response_time = current_time - highest->arrival_time;
            highest->started = true;
        }
        
        gantt_processes[gantt_count] = highest - processes;
        gantt_times[gantt_count] = current_time;
        gantt_count++;
        
        current_time += highest->remaining_time;
        highest->completion_time = current_time;
        highest->turnaround_time = highest->completion_time - highest->arrival_time;
        highest->waiting_time = highest->turnaround_time - highest->burst_time;
        highest->completed = true;
        
        gantt_times[gantt_count] = current_time;
        gantt_count++;
    }
    
    display_gantt_chart(gantt_processes, gantt_times, gantt_count);
    
    printf("\n=== Process Results ===\n");
    printf("%-5s %-15s %-12s %-10s %-8s %-12s %-10s %-10s\n", 
           "PID", "Name", "Arrival", "Burst", "Priority", "Completion", "Turnaround", "Waiting");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-8d %-12d %-10d %-10d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].priority,
               processes[i].completion_time, 
               processes[i].turnaround_time, 
               processes[i].waiting_time);
    }
    
    Analytics analytics;
    calculate_analytics(&analytics);
    display_analytics(&analytics);
}

// Round Robin Scheduling Algorithm
void round_robin_scheduling(int quantum) {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== Round Robin Scheduling (Quantum: %d) ===\n", quantum);
    reset_processes();
    
    int gantt_processes[MAX_PROCESSES * 10];
    int gantt_times[MAX_PROCESSES * 10];
    int gantt_count = 0;
    
    current_time = 0;
    int completed_count = 0;
    
    while (completed_count < process_count) {
        bool found_process = false;
        
        for (int i = 0; i < process_count; i++) {
            if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                if (!processes[i].started) {
                    processes[i].response_time = current_time - processes[i].arrival_time;
                    processes[i].started = true;
                }
                
                gantt_processes[gantt_count] = i;
                gantt_times[gantt_count] = current_time;
                gantt_count++;
                
                int execution_time = (processes[i].remaining_time < quantum) ? 
                                   processes[i].remaining_time : quantum;
                
                current_time += execution_time;
                processes[i].remaining_time -= execution_time;
                
                if (processes[i].remaining_time == 0) {
                    processes[i].completion_time = current_time;
                    processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
                    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
                    processes[i].completed = true;
                    completed_count++;
                }
                
                gantt_times[gantt_count] = current_time;
                gantt_count++;
                found_process = true;
                break;
            }
        }
        
        if (!found_process) {
            current_time++;
        }
    }
    
    display_gantt_chart(gantt_processes, gantt_times, gantt_count);
    
    printf("\n=== Process Results ===\n");
    printf("%-5s %-15s %-12s %-10s %-12s %-10s %-10s\n", 
           "PID", "Name", "Arrival", "Burst", "Completion", "Turnaround", "Waiting");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-12d %-10d %-10d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].completion_time, 
               processes[i].turnaround_time, 
               processes[i].waiting_time);
    }
    
    Analytics analytics;
    calculate_analytics(&analytics);
    display_analytics(&analytics);
}

// SRTF (Shortest Remaining Time First) Scheduling Algorithm
void srtf_scheduling() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("\n=== SRTF (Shortest Remaining Time First) Scheduling ===\n");
    reset_processes();
    
    int gantt_processes[MAX_PROCESSES * 10];
    int gantt_times[MAX_PROCESSES * 10];
    int gantt_count = 0;
    int last_process = -1;
    
    current_time = 0;
    
    while (!all_processes_completed()) {
        Process* shortest = find_shortest_job(current_time);
        
        if (shortest == NULL) {
            current_time++;
            continue;
        }
        
        if (!shortest->started) {
            shortest->response_time = current_time - shortest->arrival_time;
            shortest->started = true;
        }
        
        int current_process = shortest - processes;
        
        // Only add to Gantt chart if process changes
        if (current_process != last_process) {
            if (last_process != -1) {
                gantt_times[gantt_count] = current_time;
                gantt_count++;
            }
            gantt_processes[gantt_count] = current_process;
            gantt_times[gantt_count] = current_time;
            gantt_count++;
            last_process = current_process;
        }
        
        current_time++;
        shortest->remaining_time--;
        
        if (shortest->remaining_time == 0) {
            shortest->completion_time = current_time;
            shortest->turnaround_time = shortest->completion_time - shortest->arrival_time;
            shortest->waiting_time = shortest->turnaround_time - shortest->burst_time;
            shortest->completed = true;
            
            gantt_times[gantt_count] = current_time;
            gantt_count++;
            last_process = -1;
        }
    }
    
    display_gantt_chart(gantt_processes, gantt_times, gantt_count);
    
    printf("\n=== Process Results ===\n");
    printf("%-5s %-15s %-12s %-10s %-12s %-10s %-10s\n", 
           "PID", "Name", "Arrival", "Burst", "Completion", "Turnaround", "Waiting");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < process_count; i++) {
        printf("%-5d %-15s %-12d %-10d %-12d %-10d %-10d\n", 
               processes[i].pid, 
               processes[i].name, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].completion_time, 
               processes[i].turnaround_time, 
               processes[i].waiting_time);
    }
    
    Analytics analytics;
    calculate_analytics(&analytics);
    display_analytics(&analytics);
}

void display_menu() {
    printf("=== CPU Scheduling Simulator Menu ===\n");
    printf("1. Add Processes\n");
    printf("2. FCFS (First Come First Served)\n");
    printf("3. SJF (Shortest Job First)\n");
    printf("4. Priority Scheduling\n");
    printf("5. Round Robin\n");
    printf("6. SRTF (Shortest Remaining Time First)\n");
    printf("7. Display Processes\n");
    printf("8. Exit\n");
    printf("-------------------------------------\n");
}

void get_user_input() {
    int num_processes;
    printf("Enter number of processes: ");
    scanf("%d", &num_processes);
    
    if (num_processes <= 0 || num_processes > MAX_PROCESSES) {
        printf("Invalid number of processes!\n");
        return;
    }
    
    initialize_processes();
    
    for (int i = 0; i < num_processes; i++) {
        char name[MAX_NAME_LENGTH];
        int arrival, burst, priority;
        
        printf("\nProcess %d:\n", i + 1);
        printf("Enter process name: ");
        scanf("%s", name);
        printf("Enter arrival time: ");
        scanf("%d", &arrival);
        printf("Enter burst time: ");
        scanf("%d", &burst);
        printf("Enter priority (lower number = higher priority): ");
        scanf("%d", &priority);
        
        add_process(i + 1, name, arrival, burst, priority);
    }
    
    printf("\nProcesses added successfully!\n");
    display_processes();
}

void run_simulation() {
    if (process_count == 0) {
        printf("No processes available. Please add processes first.\n");
        return;
    }
    
    printf("Running simulation with %d processes...\n", process_count);
}
