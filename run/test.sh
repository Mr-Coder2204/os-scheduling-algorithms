#!/bin/bash

echo "Testing CPU Scheduling Algorithms"
echo ""

if [ ! -f "./executables/scheduler" ]; then
    echo "scheduler not found. Run 'make' first."
    exit 1
fi

echo "FCFS:"
./executables/scheduler fcfs tests/basic_scenario.txt
echo "_________________________________________________________________________________________"

echo "SJF:"
./executables/scheduler sjf tests/basic_scenario.txt
echo "_________________________________________________________________________________________"

echo "Priority:"
./executables/scheduler priority tests/basic_scenario.txt
echo "_________________________________________________________________________________________"

echo "Round Robin:"
./executables/scheduler rr tests/basic_scenario.txt 2
echo "_________________________________________________________________________________________"
echo ""
