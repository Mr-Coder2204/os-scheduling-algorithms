CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = cpu_scheduler
SOURCE = cpu_scheduler.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET) $(TARGET).exe

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
