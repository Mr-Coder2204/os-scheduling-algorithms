#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

void round_robin_scheduling(Process *processes, int num_processes, int time_quantum, GanttChartEntry *gantt_chart, int *gantt_size) {
    int current_time = 0;
    *gantt_size = 0;
    int *rem_time = (int *)malloc(num_processes * sizeof(int));
    for (int i = 0; i < num_processes; i++) {
        rem_time[i] = processes[i].burst_time;
    }

    int completed = 0;
    while (completed != num_processes) {
        int all_arrived = 1;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time > current_time && rem_time[i] > 0) {
                all_arrived = 0;
            }
        }

        if (all_arrived) {
            int all_done = 1;
            for (int i = 0; i < num_processes; i++) {
                if (rem_time[i] > 0) {
                    all_done = 0;
                    if (rem_time[i] > time_quantum) {
                        strcpy(gantt_chart[*gantt_size].process_id, processes[i].process_id);
                        gantt_chart[*gantt_size].start_time = current_time;
                        current_time += time_quantum;
                        gantt_chart[*gantt_size].end_time = current_time;
                        (*gantt_size)++;
                        rem_time[i] -= time_quantum;
                    } else {
                        strcpy(gantt_chart[*gantt_size].process_id, processes[i].process_id);
                        gantt_chart[*gantt_size].start_time = current_time;
                        current_time += rem_time[i];
                        gantt_chart[*gantt_size].end_time = current_time;
                        (*gantt_size)++;
                        rem_time[i] = 0;
                        completed++;
                    }
                }
            }
            if (all_done) break;
        } else {
            current_time++;
        }
    }

    free(rem_time);
}