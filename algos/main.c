#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

// Read process data from file
int read_file(char *filename, Process *p) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Cannot open file\n");
        return 0;
    }

    char line[100];
    int count = 0;
    
    // Read each line from file
    while (fgets(line, sizeof(line), f)) {
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }
        
        char id[10];
        int arr, burst, prio;
        
        // Parse: ProcessID ArrivalTime BurstTime Priority
        if (sscanf(line, "%s %d %d %d", id, &arr, &burst, &prio) == 4) {
            strcpy(p[count].id, id);
            p[count].arr = arr;
            p[count].burst = burst;
            p[count].prio = prio;
            p[count].rem = burst;  // initially same as burst time
            count++;
        }
    }
    
    fclose(f);
    
    // Display loaded processes
    printf("Loaded %d processes\n", count);
    printf("Process  Arrival  Burst  Priority\n");
    for (int i = 0; i < count; i++) {
        printf("%-8s %-7d %-6d %d\n", p[i].id, p[i].arr, p[i].burst, p[i].prio);
    }
    printf("\n");
    
    return count;
}

// Display Gantt chart
void show_gantt(Gantt *g, int size) {
    printf("Gantt Chart:\n");
    
    // Print process boxes
    for (int i = 0; i < size; i++) {
        printf("| %-3s ", g[i].id);
    }
    printf("|\n");
    
    // Print time line below
    for (int i = 0; i < size; i++) {
        printf("%-6d", g[i].start);
    }
    printf("%-6d\n\n", g[size-1].end);
}

// Calculate performance metrics
void calculate(Process *p, int n, Gantt *g, int size) {
    float total_wait = 0;
    float total_turn = 0;
    int total_burst = 0;
    int last_time = 0;

    // Calculate times for each process
    for (int i = 0; i < n; i++) {
        total_burst += p[i].burst;
        int comp_time = 0;
        
        // Find completion time from gantt chart
        for (int j = 0; j < size; j++) {
            if (strcmp(p[i].id, g[j].id) == 0) {
                if (g[j].end > comp_time) {
                    comp_time = g[j].end;
                }
            }
        }

        // Calculate turnaround and waiting times
        float turn_time = comp_time - p[i].arr;
        float wait_time = turn_time - p[i].burst;
        total_turn += turn_time;
        total_wait += wait_time;

        if (comp_time > last_time) {
            last_time = comp_time;
        }
    }

    // Calculate CPU utilization
    float cpu_util = (float)total_burst / last_time * 100;

    // Display results
    printf("Results:\n");
    printf("  Average Waiting Time    : %.2f\n", total_wait / n);
    printf("  Average Turnaround Time : %.2f\n", total_turn / n);
    printf("  CPU Utilization         : %.2f%%\n", cpu_util);
}

// Main function
int main(int argc, char *argv[]) {
    char algo[20];
    char filename[100];
    int q = 2;  // default time quantum for round robin
    
    // Check command line arguments
    if (argc < 3) {
        printf("Usage: %s algorithm filename [quantum]\n", argv[0]);
        return 1;
    }
    
    strcpy(algo, argv[1]);
    strcpy(filename, argv[2]);
    if (argc > 3) {
        q = atoi(argv[3]);  // get time quantum if provided
    }

    Process p[100];
    int n = read_file(filename, p);
    
    if (n == 0) {
        printf("Error reading file\n");
        return 1;
    }

    Gantt g[500];  // array to store gantt chart entries
    int gsize = 0;

    printf("Algorithm: %s\n", algo);

    // Run the selected algorithm
    if (strcmp(algo, "fcfs") == 0) {
        fcfs(p, n, g, &gsize);
    } else if (strcmp(algo, "sjf") == 0) {
        sjf(p, n, g, &gsize);
    } else if (strcmp(algo, "priority") == 0) {
        priority(p, n, g, &gsize);
    } else if (strcmp(algo, "rr") == 0) {
        rr(p, n, q, g, &gsize);
    }

    // Display results
    show_gantt(g, gsize);
    calculate(p, n, g, gsize);

    return 0;
}