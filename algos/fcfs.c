#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// Comparison function for qsort to sort by arrival time
int compare_arrival_time(const void *a, const void *b) {
    Process *p1 = (Process *)a;
    Process *p2 = (Process *)b;
    return p1->arrival_time - p2->arrival_time;
}

void fcfs_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size) {
    qsort(processes, num_processes, sizeof(Process), compare_arrival_time);

    int current_time = 0;
    *gantt_size = 0;

    for (int i = 0; i < num_processes; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }

        strcpy(gantt_chart[*gantt_size].process_id, processes[i].process_id);
        gantt_chart[*gantt_size].start_time = current_time;
        gantt_chart[*gantt_size].end_time = current_time + processes[i].burst_time;
        (*gantt_size)++;

        current_time += processes[i].burst_time;
    }
}