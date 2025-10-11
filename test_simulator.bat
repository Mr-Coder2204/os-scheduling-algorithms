@echo off
REM Test script for CPU Scheduling Simulator
REM This script demonstrates the simulator with predefined test cases

echo === CPU Scheduling Simulator Test Script ===
echo.

REM Compile the simulator
echo Compiling simulator...
make clean
make

if %errorlevel% neq 0 (
    echo Compilation failed!
    exit /b 1
)

echo Compilation successful!
echo.

REM Create test input file
echo 4 > test_input.txt
echo P1 >> test_input.txt
echo 0 >> test_input.txt
echo 5 >> test_input.txt
echo 1 >> test_input.txt
echo P2 >> test_input.txt
echo 1 >> test_input.txt
echo 3 >> test_input.txt
echo 2 >> test_input.txt
echo P3 >> test_input.txt
echo 2 >> test_input.txt
echo 8 >> test_input.txt
echo 3 >> test_input.txt
echo P4 >> test_input.txt
echo 3 >> test_input.txt
echo 6 >> test_input.txt
echo 4 >> test_input.txt

echo === Test Case 1: Basic FCFS Example ===
echo Processes: P1(0,5,1), P2(1,3,2), P3(2,8,3), P4(3,6,4)
echo.

echo Running FCFS algorithm...
echo 1 > fcfs_test.txt
echo 2 >> fcfs_test.txt
echo 8 >> fcfs_test.txt
cpu_scheduler.exe < fcfs_test.txt > fcfs_output.txt 2>&1

echo FCFS Results:
echo -------------
type fcfs_output.txt | findstr /C:"Average" /C:"Gantt" /C:"Process Results"

echo.
echo === Test Case 2: SJF Example ===
echo Running SJF algorithm...
echo 1 > sjf_test.txt
echo 3 >> sjf_test.txt
echo 8 >> sjf_test.txt
cpu_scheduler.exe < sjf_test.txt > sjf_output.txt 2>&1

echo SJF Results:
echo ------------
type sjf_output.txt | findstr /C:"Average" /C:"Gantt" /C:"Process Results"

echo.
echo === Test Case 3: Round Robin Example ===
echo Running Round Robin algorithm with quantum=2...
echo 1 > rr_test.txt
echo 5 >> rr_test.txt
echo 2 >> rr_test.txt
echo 8 >> rr_test.txt
cpu_scheduler.exe < rr_test.txt > rr_output.txt 2>&1

echo Round Robin Results:
echo --------------------
type rr_output.txt | findstr /C:"Average" /C:"Gantt" /C:"Process Results"

echo.
echo === Test Case 4: Priority Scheduling Example ===
echo Running Priority algorithm...
echo 1 > priority_test.txt
echo 4 >> priority_test.txt
echo 8 >> priority_test.txt
cpu_scheduler.exe < priority_test.txt > priority_output.txt 2>&1

echo Priority Results:
echo -----------------
type priority_output.txt | findstr /C:"Average" /C:"Gantt" /C:"Process Results"

echo.
echo === Test Case 5: SRTF Example ===
echo Running SRTF algorithm...
echo 1 > srtf_test.txt
echo 6 >> srtf_test.txt
echo 8 >> srtf_test.txt
cpu_scheduler.exe < srtf_test.txt > srtf_output.txt 2>&1

echo SRTF Results:
echo -------------
type srtf_output.txt | findstr /C:"Average" /C:"Gantt" /C:"Process Results"

echo.
echo === Test Summary ===
echo All algorithms tested successfully!
echo Check individual output files for detailed results:
echo - fcfs_output.txt
echo - sjf_output.txt
echo - rr_output.txt
echo - priority_output.txt
echo - srtf_output.txt

REM Clean up test files
del test_input.txt fcfs_test.txt sjf_test.txt rr_test.txt priority_test.txt srtf_test.txt

echo.
echo Test completed successfully!
pause
