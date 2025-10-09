#include <stdio.h>
#include "scheduler.h"

void plot_gantt_chart(GanttChartEntry *gantt_chart, int gantt_size) {
    printf("\nGantt Chart:\n");
    for (int i = 0; i < gantt_size; i++) {
        printf("| %s ", gantt_chart[i].process_id);
    }
    printf("|\n");

    for (int i = 0; i < gantt_size; i++) {
        printf("%d    %d", gantt_chart[i].start_time, gantt_chart[i].end_time);
    }
    printf("\n");
}
