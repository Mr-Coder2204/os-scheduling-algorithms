#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "scheduler.h"

void priority_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size) {
    int current_time = 0;
    *gantt_size = 0;
    int completed = 0;
    int *is_completed = (int *)calloc(num_processes, sizeof(int));

    while (completed != num_processes) {
        int highest_priority_index = -1;
        int highest_priority = INT_MAX;

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && is_completed[i] == 0) {
                if (processes[i].priority < highest_priority) {
                    highest_priority = processes[i].priority;
                    highest_priority_index = i;
                }
            }
        }

        if (highest_priority_index == -1) {
            current_time++;
        } else {
            strcpy(gantt_chart[*gantt_size].process_id, processes[highest_priority_index].process_id);
            gantt_chart[*gantt_size].start_time = current_time;
            gantt_chart[*gantt_size].end_time = current_time + processes[highest_priority_index].burst_time;
            (*gantt_size)++;

            current_time += processes[highest_priority_index].burst_time;
            is_completed[highest_priority_index] = 1;
            completed++;
        }
    }

    free(is_completed);
}