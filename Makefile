# Simple Makefile for CPU Scheduling project
CC=gcc
CFLAGS=-Wall

all: scheduler

# Link all object files to create final executable
scheduler: main.o fcfs.o sjf.o priority.o round_robin.o
	$(CC) -o executables/scheduler executables/main.o executables/fcfs.o executables/sjf.o executables/priority.o executables/round_robin.o

main.o: algos/main.c algos/scheduler.h
	$(CC) $(CFLAGS) -c algos/main.c -o executables/main.o

fcfs.o: algos/fcfs.c algos/scheduler.h
	$(CC) $(CFLAGS) -c algos/fcfs.c -o executables/fcfs.o

sjf.o: algos/sjf.c algos/scheduler.h
	$(CC) $(CFLAGS) -c algos/sjf.c -o executables/sjf.o

priority.o: algos/priority.c algos/scheduler.h
	$(CC) $(CFLAGS) -c algos/priority.c -o executables/priority.o

round_robin.o: algos/round_robin.c algos/scheduler.h
	$(CC) $(CFLAGS) -c algos/round_robin.c -o executables/round_robin.o

clean:
	rm -f executables/*.o executables/scheduler

# Run basic test with all algorithms
test:
	./executables/scheduler fcfs tests/basic_scenario.txt
	./executables/scheduler sjf tests/basic_scenario.txt
	./executables/scheduler priority tests/basic_scenario.txt
	./executables/scheduler rr tests/basic_scenario.txt 2