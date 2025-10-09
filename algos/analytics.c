#include <stdio.h>
#include <string.h>
#include "scheduler.h"

void calculate_analytics(Process *processes, int num_processes, GanttChartEntry *gantt_chart, int gantt_size) {
    float total_waiting_time = 0;
    float total_turnaround_time = 0;
    float total_burst_time = 0;
    int last_completion_time = 0;

    for (int i = 0; i < num_processes; i++) {
        total_burst_time += processes[i].burst_time;
        int completion_time = 0;
        for (int j = 0; j < gantt_size; j++) {
            if (strcmp(processes[i].process_id, gantt_chart[j].process_id) == 0) {
                if (gantt_chart[j].end_time > completion_time) {
                    completion_time = gantt_chart[j].end_time;
                }
            }
        }

        float turnaround_time = completion_time - processes[i].arrival_time;
        float waiting_time = turnaround_time - processes[i].burst_time;
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;

        if (completion_time > last_completion_time) {
            last_completion_time = completion_time;
        }
    }

    float cpu_utilization = (total_burst_time / last_completion_time) * 100;

    printf("\nAnalytics:\n");
    printf("  Average Waiting Time: %.2f\n", total_waiting_time / num_processes);
    printf("  Average Turnaround Time: %.2f\n", total_turnaround_time / num_processes);
    printf("  CPU Utilization: %.2f%%\n", cpu_utilization);
}
