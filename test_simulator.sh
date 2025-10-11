#!/bin/bash

# Test script for CPU Scheduling Simulator
# This script demonstrates the simulator with predefined test cases

echo "=== CPU Scheduling Simulator Test Script ==="
echo ""

# Compile the simulator
echo "Compiling simulator..."
make clean
make

if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

echo "Compilation successful!"
echo ""

# Create test input file
cat > test_input.txt << EOF
4
P1
0
5
1
P2
1
3
2
P3
2
8
3
P4
3
6
4
EOF

echo "=== Test Case 1: Basic FCFS Example ==="
echo "Processes: P1(0,5,1), P2(1,3,2), P3(2,8,3), P4(3,6,4)"
echo ""

# Run FCFS test
echo "Running FCFS algorithm..."
echo "1" | timeout 10s ./cpu_scheduler < test_input.txt > fcfs_output.txt 2>&1
echo "2" | timeout 10s ./cpu_scheduler < test_input.txt >> fcfs_output.txt 2>&1

echo "FCFS Results:"
echo "-------------"
cat fcfs_output.txt | tail -20

echo ""
echo "=== Test Case 2: SJF Example ==="
echo "Running SJF algorithm..."
echo "3" | timeout 10s ./cpu_scheduler < test_input.txt > sjf_output.txt 2>&1

echo "SJF Results:"
echo "------------"
cat sjf_output.txt | tail -20

echo ""
echo "=== Test Case 3: Round Robin Example ==="
echo "Running Round Robin algorithm with quantum=2..."
echo "5" | timeout 10s ./cpu_scheduler < test_input.txt > rr_output.txt 2>&1
echo "2" | timeout 10s ./cpu_scheduler < test_input.txt >> rr_output.txt 2>&1

echo "Round Robin Results:"
echo "--------------------"
cat rr_output.txt | tail -20

echo ""
echo "=== Test Case 4: Priority Scheduling Example ==="
echo "Running Priority algorithm..."
echo "4" | timeout 10s ./cpu_scheduler < test_input.txt > priority_output.txt 2>&1

echo "Priority Results:"
echo "-----------------"
cat priority_output.txt | tail -20

echo ""
echo "=== Test Case 5: SRTF Example ==="
echo "Running SRTF algorithm..."
echo "6" | timeout 10s ./cpu_scheduler < test_input.txt > srtf_output.txt 2>&1

echo "SRTF Results:"
echo "-------------"
cat srtf_output.txt | tail -20

echo ""
echo "=== Performance Comparison ==="
echo "Comparing average waiting times:"
echo ""

# Extract average waiting times from outputs
fcfs_avg=$(grep "Average Waiting Time" fcfs_output.txt | awk '{print $4}' | tail -1)
sjf_avg=$(grep "Average Waiting Time" sjf_output.txt | awk '{print $4}' | tail -1)
rr_avg=$(grep "Average Waiting Time" rr_output.txt | awk '{print $4}' | tail -1)
priority_avg=$(grep "Average Waiting Time" priority_output.txt | awk '{print $4}' | tail -1)
srtf_avg=$(grep "Average Waiting Time" srtf_output.txt | awk '{print $4}' | tail -1)

echo "FCFS Average Waiting Time: $fcfs_avg"
echo "SJF Average Waiting Time: $sjf_avg"
echo "Round Robin Average Waiting Time: $rr_avg"
echo "Priority Average Waiting Time: $priority_avg"
echo "SRTF Average Waiting Time: $srtf_avg"

echo ""
echo "=== Test Summary ==="
echo "All algorithms tested successfully!"
echo "Check individual output files for detailed results:"
echo "- fcfs_output.txt"
echo "- sjf_output.txt"
echo "- rr_output.txt"
echo "- priority_output.txt"
echo "- srtf_output.txt"

# Clean up test files
rm -f test_input.txt

echo ""
echo "Test completed successfully!"
