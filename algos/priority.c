#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// Priority Scheduling - always pick highest priority process (lowest number)
void priority(Process *p, int n, Gantt *g, int *size) {
    int t = 0;  // current time
    *size = 0;
    int done[100] = {0};  // track completed processes
    int completed = 0;

    while (completed != n) {
        int highest = -1;
        int min_prio = 999;  // find lowest priority number (highest priority)

        // Find highest priority process that has arrived
        for (int i = 0; i < n; i++) {
            if (p[i].arr <= t && done[i] == 0) {
                if (p[i].prio < min_prio) {
                    min_prio = p[i].prio;
                    highest = i;
                }
            }
        }

        if (highest == -1) {
            t++;  // no process available, wait
        } else {
            // Run the highest priority process
            strcpy(g[*size].id, p[highest].id);
            g[*size].start = t;
            g[*size].end = t + p[highest].burst;
            (*size)++;

            t += p[highest].burst;
            done[highest] = 1;
            completed++;
        }
    }
}