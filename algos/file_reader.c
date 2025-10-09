#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scheduler.h"

#define MAX_LINE_LENGTH 256
#define MAX_PROCESSES 100

int load_processes_from_file(const char *filename, Process *processes, int max_processes) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int process_count = 0;
    int line_number = 0;

    printf("📖 Loading test scenario from: %s\n", filename);
    
    while (fgets(line, sizeof(line), file) && process_count < max_processes) {
        line_number++;
        
        // Skip empty lines and comments
        if (line[0] == '\n' || line[0] == '#' || line[0] == '\0') {
            continue;
        }

        // Remove trailing whitespace and newline
        char *end = line + strlen(line) - 1;
        while (end > line && isspace((unsigned char)*end)) {
            end--;
        }
        *(end + 1) = '\0';

        // Parse process data: ProcessID ArrivalTime BurstTime Priority
        char process_id[10];
        int arrival_time, burst_time, priority;
        
        int parsed = sscanf(line, "%9s %d %d %d", process_id, &arrival_time, &burst_time, &priority);
        
        if (parsed != 4) {
            fprintf(stderr, "Warning: Skipping invalid line %d: '%s'\n", line_number, line);
            continue;
        }

        // Validate input ranges
        if (arrival_time < 0 || burst_time <= 0 || priority < 1) {
            fprintf(stderr, "Warning: Invalid data on line %d - ArrivalTime >= 0, BurstTime > 0, Priority >= 1\n", line_number);
            continue;
        }

        // Store process data
        strncpy(processes[process_count].process_id, process_id, sizeof(processes[process_count].process_id) - 1);
        processes[process_count].process_id[sizeof(processes[process_count].process_id) - 1] = '\0';
        processes[process_count].arrival_time = arrival_time;
        processes[process_count].burst_time = burst_time;
        processes[process_count].priority = priority;
        processes[process_count].remaining_time = burst_time;  // Initialize remaining time
        
        process_count++;
    }

    fclose(file);

    if (process_count == 0) {
        fprintf(stderr, "Error: No valid processes found in file '%s'\n", filename);
        return -1;
    }

    printf("✅ Loaded %d processes successfully\n\n", process_count);
    
    // Display loaded processes
    printf("📊 Process Set:\n");
    printf("   Process │ Arrival │ Burst │ Priority\n");
    printf("   ────────┼─────────┼───────┼─────────\n");
    for (int i = 0; i < process_count; i++) {
        printf("   %-7s │   %-5d │  %-4d │    %-4d\n", 
               processes[i].process_id, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].priority);
    }
    printf("\n");

    return process_count;
}

void print_test_file_info(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("📋 Test Scenario Description:\n");
    
    // Print comment lines as description
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' && line[1] != ' ' && strstr(line, "Format:") == NULL) {
            // Print description comments (skip format comments)
            printf("   %s", line + 2);  // Skip "# "
        } else if (line[0] != '#') {
            // Stop at first non-comment line
            break;
        }
    }
    printf("\n");
    
    fclose(file);
}
