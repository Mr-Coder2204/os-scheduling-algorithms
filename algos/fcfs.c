#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// First Come First Serve - processes run in order of arrival
void fcfs(Process *p, int n, Gantt *g, int *size) {
    int t = 0;  // current time
    *size = 0;
    
    // Process each one in order
    for (int i = 0; i < n; i++) {
        // Wait for process to arrive if needed
        if (t < p[i].arr) {
            t = p[i].arr;
        }
        
        // Add to gantt chart
        strcpy(g[*size].id, p[i].id);
        g[*size].start = t;
        g[*size].end = t + p[i].burst;
        (*size)++;
        
        // Move time forward
        t += p[i].burst;
    }
}