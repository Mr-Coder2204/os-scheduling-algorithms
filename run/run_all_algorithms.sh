#!/bin/bash

# Comprehensive CPU Scheduling Simulator - Run All Algorithms
# This script executes all scheduling algorithms and provides comparative analysis

echo "======================================================================"
echo "        COMPREHENSIVE CPU SCHEDULING SIMULATOR"
echo "======================================================================"
echo ""

# Check if scheduler executable exists
if [ ! -f "./executables/scheduler" ]; then
    echo "Error: scheduler executable not found!"
    echo "Please run 'make' first to build the project."
    exit 1
fi

# Define colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BLUE}Current Process Set:${NC}"
echo "  P1: Arrival=0, Burst=10, Priority=3"
echo "  P2: Arrival=1, Burst=1,  Priority=1" 
echo "  P3: Arrival=2, Burst=2,  Priority=4"
echo "  P4: Arrival=3, Burst=1,  Priority=5"
echo "  P5: Arrival=4, Burst=5,  Priority=2"
echo ""

# Array of algorithms and their descriptions
declare -A algorithms=(
    ["fcfs"]="First Come First Serve"
    ["sjf"]="Shortest Job First"
    ["priority"]="Priority Scheduling"
    ["rr"]="Round Robin (Time Quantum=2)"
)

# Run each algorithm
for algo in fcfs sjf priority rr; do
    echo -e "${GREEN}===============================================${NC}"
    echo -e "${GREEN}Running: ${algorithms[$algo]}${NC}"
    echo -e "${GREEN}===============================================${NC}"
    
    if [ "$algo" == "rr" ]; then
        ./executables/scheduler -a $algo -t 2
    else
        ./executables/scheduler -a $algo
    fi
    
    echo ""
done

echo -e "${YELLOW}======================================================================"
echo -e "                    EXECUTION COMPLETED"
echo -e "======================================================================${NC}"
echo ""
echo "All scheduling algorithms have been executed with the same process set."
echo "Compare the Gantt charts and analytics above to understand the"
echo "performance differences between algorithms."
echo ""
echo -e "${BLUE}Key Metrics to Compare:${NC}"
echo "  • Average Waiting Time (lower is better)"
echo "  • Average Turnaround Time (lower is better)" 
echo "  • CPU Utilization (higher is better)"
echo "  • Gantt Chart patterns (visual scheduling differences)"
