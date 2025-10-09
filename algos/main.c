#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include "scheduler.h"

int main(int argc, char *argv[]) {
    char *algorithm = NULL;
    char *test_file = NULL;
    int time_quantum = 2;
    int opt;

    while ((opt = getopt(argc, argv, "a:t:f:")) != -1) {
        switch (opt) {
            case 'a':
                algorithm = optarg;
                break;
            case 't':
                time_quantum = atoi(optarg);
                break;
            case 'f':
                test_file = optarg;
                break;
            default:
                fprintf(stderr, "Usage: %s -a <algorithm> [-t <time_quantum>] [-f <test_file>]\n", argv[0]);
                fprintf(stderr, "  -a <algorithm>    : Algorithm to use (fcfs, sjf, priority, rr)\n");
                fprintf(stderr, "  -t <time_quantum> : Time quantum for Round Robin (default: 2)\n");
                fprintf(stderr, "  -f <test_file>    : Test data file to use\n");
                exit(EXIT_FAILURE);
        }
    }

    if (algorithm == NULL) {
        fprintf(stderr, "Error: Algorithm must be specified with -a option\n");
        fprintf(stderr, "Usage: %s -a <algorithm> [-t <time_quantum>] [-f <test_file>]\n", argv[0]);
        fprintf(stderr, "Available algorithms: fcfs, sjf, priority, rr\n");
        exit(EXIT_FAILURE);
    }

    if (test_file == NULL) {
        fprintf(stderr, "Error: Test file must be specified with -f option\n");
        fprintf(stderr, "Usage: %s -a <algorithm> [-t <time_quantum>] [-f <test_file>]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Process processes[100];  // Maximum 100 processes
    int num_processes = load_processes_from_file(test_file, processes, 100);
    
    if (num_processes <= 0) {
        fprintf(stderr, "Error: Failed to load processes from file '%s'\n", test_file);
        exit(EXIT_FAILURE);
    }

    // Print test file description
    print_test_file_info(test_file);

    GanttChartEntry gantt_chart[1000];  // Increased size for larger test cases
    int gantt_size = 0;

    printf("🔄 Running %s algorithm...\n\n", 
           strcmp(algorithm, "fcfs") == 0 ? "First Come First Serve (FCFS)" :
           strcmp(algorithm, "sjf") == 0 ? "Shortest Job First (SJF)" :
           strcmp(algorithm, "priority") == 0 ? "Priority Scheduling" :
           strcmp(algorithm, "rr") == 0 ? "Round Robin" : "Unknown");

    if (strcmp(algorithm, "fcfs") == 0) {
        fcfs_scheduling(processes, num_processes, gantt_chart, &gantt_size);
    } else if (strcmp(algorithm, "sjf") == 0) {
        sjf_scheduling(processes, num_processes, gantt_chart, &gantt_size);
    } else if (strcmp(algorithm, "priority") == 0) {
        priority_scheduling(processes, num_processes, gantt_chart, &gantt_size);
    } else if (strcmp(algorithm, "rr") == 0) {
        round_robin_scheduling(processes, num_processes, time_quantum, gantt_chart, &gantt_size);
    } else {
        fprintf(stderr, "Invalid algorithm: %s\n", algorithm);
        exit(EXIT_FAILURE);
    }

    plot_gantt_chart(gantt_chart, gantt_size);
    calculate_analytics(processes, num_processes, gantt_chart, gantt_size);

    return 0;
}
