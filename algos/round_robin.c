#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// Round Robin - each process gets fixed time slice, then rotate
void rr(Process *p, int n, int q, Gantt *g, int *size) {
    int t = 0;  // current time
    *size = 0;
    int rem[100];  // remaining time for each process
    
    // Initialize remaining times
    for (int i = 0; i < n; i++) {
        rem[i] = p[i].burst;
    }

    int completed = 0;
    while (completed != n) {
        // Go through each process in round robin fashion
        for (int i = 0; i < n; i++) {
            if (rem[i] > 0) {  // if process still has time left
                strcpy(g[*size].id, p[i].id);
                g[*size].start = t;
                
                if (rem[i] > q) {
                    // Process runs for full time quantum
                    t += q;
                    rem[i] -= q;
                } else {
                    // Process finishes
                    t += rem[i];
                    rem[i] = 0;
                    completed++;
                }
                
                g[*size].end = t;
                (*size)++;
            }
        }
    }
}