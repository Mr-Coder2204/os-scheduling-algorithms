#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "scheduler.h"

void sjf_scheduling(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int *gantt_size) {
    int current_time = 0;
    *gantt_size = 0;
    int completed = 0;
    int *is_completed = (int *)calloc(num_processes, sizeof(int));

    while (completed != num_processes) {
        int shortest_index = -1;
        int shortest_burst = INT_MAX;

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && is_completed[i] == 0) {
                if (processes[i].burst_time < shortest_burst) {
                    shortest_burst = processes[i].burst_time;
                    shortest_index = i;
                }
            }
        }

        if (shortest_index == -1) {
            current_time++;
        } else {
            strcpy(gantt_chart[*gantt_size].process_id, processes[shortest_index].process_id);
            gantt_chart[*gantt_size].start_time = current_time;
            gantt_chart[*gantt_size].end_time = current_time + processes[shortest_index].burst_time;
            (*gantt_size)++;

            current_time += processes[shortest_index].burst_time;
            is_completed[shortest_index] = 1;
            completed++;
        }
    }

    free(is_completed);
}