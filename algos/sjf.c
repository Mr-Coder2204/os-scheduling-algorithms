#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// Shortest Job First - always pick process with shortest burst time
void sjf(Process *p, int n, Gantt *g, int *size) {
    int t = 0;  // current time
    *size = 0;
    int done[100] = {0};  // track completed processes
    int completed = 0;

    while (completed != n) {
        int shortest = -1;
        int min_burst = 999;

        // Find shortest job that has arrived
        for (int i = 0; i < n; i++) {
            if (p[i].arr <= t && done[i] == 0) {
                if (p[i].burst < min_burst) {
                    min_burst = p[i].burst;
                    shortest = i;
                }
            }
        }

        if (shortest == -1) {
            t++;  // no process available, wait
        } else {
            // Run the shortest process
            strcpy(g[*size].id, p[shortest].id);
            g[*size].start = t;
            g[*size].end = t + p[shortest].burst;
            (*size)++;

            t += p[shortest].burst;
            done[shortest] = 1;
            completed++;
        }
    }
}