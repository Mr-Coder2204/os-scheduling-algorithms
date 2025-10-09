# Comprehensive CPU Scheduling Simulator Makefile
# Organized project structure with algos/, executables/, and run/ directories

CC=gcc
CFLAGS=-Wall -Wextra -std=c99
SRCDIR=algos
BUILDDIR=executables
SCRIPTSDIR=run

# Source files
SOURCES=$(wildcard $(SRCDIR)/*.c)
OBJECTS=$(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
TARGET=$(BUILDDIR)/scheduler

# Default target
all: $(TARGET)

# Create build directory if it doesn't exist
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Link the final executable
$(TARGET): $(OBJECTS) | $(BUILDDIR)
	$(CC) $(OBJECTS) -o $(TARGET)
	@echo "✅ Build completed: $(TARGET)"

# Compile source files to object files
$(BUILDDIR)/%.o: $(SRCDIR)/%.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Individual object file targets (for specific compilation)
$(BUILDDIR)/main.o: $(SRCDIR)/main.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/main.c -o $(BUILDDIR)/main.o

$(BUILDDIR)/fcfs.o: $(SRCDIR)/fcfs.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/fcfs.c -o $(BUILDDIR)/fcfs.o

$(BUILDDIR)/sjf.o: $(SRCDIR)/sjf.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/sjf.c -o $(BUILDDIR)/sjf.o

$(BUILDDIR)/priority.o: $(SRCDIR)/priority.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/priority.c -o $(BUILDDIR)/priority.o

$(BUILDDIR)/round_robin.o: $(SRCDIR)/round_robin.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/round_robin.c -o $(BUILDDIR)/round_robin.o

$(BUILDDIR)/gantt_chart.o: $(SRCDIR)/gantt_chart.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/gantt_chart.c -o $(BUILDDIR)/gantt_chart.o

$(BUILDDIR)/analytics.o: $(SRCDIR)/analytics.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/analytics.c -o $(BUILDDIR)/analytics.o

$(BUILDDIR)/file_reader.o: $(SRCDIR)/file_reader.c $(SRCDIR)/scheduler.h | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/file_reader.c -o $(BUILDDIR)/file_reader.o

# Run comprehensive test suite with all scenarios
test-all: $(TARGET)
	@echo "🚀 Running comprehensive CPU scheduling test suite..."
	@chmod +x $(SCRIPTSDIR)/run_all_tests.sh
	@$(SCRIPTSDIR)/run_all_tests.sh

# Quick test with basic scenario (legacy compatibility)
run-all: $(TARGET)
	@echo "🚀 Running quick test with basic scenario..."
	@echo "📝 For comprehensive testing, use 'make test-all'"
	@echo ""
	@$(TARGET) -a fcfs -f tests/data/basic_scenario.txt
	@echo ""
	@$(TARGET) -a sjf -f tests/data/basic_scenario.txt  
	@echo ""
	@$(TARGET) -a priority -f tests/data/basic_scenario.txt
	@echo ""
	@$(TARGET) -a rr -t 2 -f tests/data/basic_scenario.txt

# Run individual algorithms with basic scenario
run-fcfs: $(TARGET)
	$(TARGET) -a fcfs -f tests/data/basic_scenario.txt

run-sjf: $(TARGET)
	$(TARGET) -a sjf -f tests/data/basic_scenario.txt

run-priority: $(TARGET)
	$(TARGET) -a priority -f tests/data/basic_scenario.txt

run-rr: $(TARGET)
	$(TARGET) -a rr -t 2 -f tests/data/basic_scenario.txt

# Test specific scenarios
test-basic: $(TARGET)
	@echo "🧪 Testing basic scenario with all algorithms..."
	@$(TARGET) -a fcfs -f tests/data/basic_scenario.txt
	@$(TARGET) -a sjf -f tests/data/basic_scenario.txt
	@$(TARGET) -a priority -f tests/data/basic_scenario.txt
	@$(TARGET) -a rr -t 2 -f tests/data/basic_scenario.txt

test-workload: $(TARGET)
	@echo "🧪 Testing high workload scenario with all algorithms..."
	@$(TARGET) -a fcfs -f tests/data/high_workload.txt
	@$(TARGET) -a sjf -f tests/data/high_workload.txt
	@$(TARGET) -a priority -f tests/data/high_workload.txt
	@$(TARGET) -a rr -t 2 -f tests/data/high_workload.txt

test-starvation: $(TARGET)
	@echo "🧪 Testing starvation scenario with all algorithms..."
	@$(TARGET) -a fcfs -f tests/data/starvation_test.txt
	@$(TARGET) -a sjf -f tests/data/starvation_test.txt
	@$(TARGET) -a priority -f tests/data/starvation_test.txt
	@$(TARGET) -a rr -t 2 -f tests/data/starvation_test.txt

# Test custom file
test-custom: $(TARGET)
	@if [ -z "$(FILE)" ]; then \
		echo "❌ Error: Please specify a test file with FILE=path/to/file.txt"; \
		echo "Example: make test-custom FILE=tests/data/basic_scenario.txt"; \
		exit 1; \
	fi
	@echo "🧪 Testing custom scenario: $(FILE)"
	@$(TARGET) -a fcfs -f $(FILE)
	@$(TARGET) -a sjf -f $(FILE)
	@$(TARGET) -a priority -f $(FILE)
	@$(TARGET) -a rr -t 2 -f $(FILE)

# Development utilities
rebuild: clean all

install: $(TARGET)
	@echo "📦 Installing scheduler to system..."
	@if [ -w /usr/local/bin ]; then \
		cp $(TARGET) /usr/local/bin/scheduler; \
		echo "✅ Installed to /usr/local/bin/scheduler"; \
	else \
		echo "❌ No write permission to /usr/local/bin. Run with sudo or choose different location."; \
	fi

# Debugging target
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# Release target with optimizations
release: CFLAGS += -O2 -DNDEBUG -s
release: $(TARGET)

# Show project structure
tree:
	@echo "📁 Project Structure:"
	@find . -type f \( -name "*.c" -o -name "*.h" -o -name "Makefile" -o -name "*.sh" -o -name "*.md" \) | grep -v ".git" | sort

# Show build information
info:
	@echo "🔧 Build Information:"
	@echo "  Compiler: $(CC)"
	@echo "  Flags: $(CFLAGS)"
	@echo "  Source Directory: $(SRCDIR)"
	@echo "  Build Directory: $(BUILDDIR)"
	@echo "  Target: $(TARGET)"
	@echo "  Sources: $(SOURCES)"

# Clean build artifacts
clean:
	@echo "🧹 Cleaning build artifacts..."
	rm -rf $(BUILDDIR)
	@echo "✅ Clean completed"

# Help target
help:
	@echo "📖 Available Targets:"
	@echo ""
	@echo "🔨 Build Targets:"
	@echo "  all           - Build the project (default)"
	@echo "  clean         - Remove build artifacts"
	@echo "  rebuild       - Clean and build from scratch"
	@echo "  debug         - Build with debug symbols"
	@echo "  release       - Build optimized release version"
	@echo ""
	@echo "🧪 Testing Targets:"
	@echo "  test-all      - Run comprehensive test suite (all scenarios)"
	@echo "  run-all       - Quick test with basic scenario (legacy)"
	@echo "  test-basic    - Test basic scenario with all algorithms"
	@echo "  test-workload - Test high workload scenario"
	@echo "  test-starvation - Test starvation scenario"
	@echo "  test-custom FILE=<file> - Test custom scenario file"
	@echo ""
	@echo "🚀 Individual Algorithm Runs:"
	@echo "  run-fcfs      - Run FCFS with basic scenario"
	@echo "  run-sjf       - Run SJF with basic scenario"
	@echo "  run-priority  - Run Priority with basic scenario"
	@echo "  run-rr        - Run Round Robin with basic scenario"
	@echo ""
	@echo "🛠️ Utility Targets:"
	@echo "  install       - Install to system PATH"
	@echo "  tree          - Show project file structure" 
	@echo "  info          - Show build configuration"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "📁 Test Data Files:"
	@echo "  tests/data/basic_scenario.txt     - Standard mixed workload"
	@echo "  tests/data/high_workload.txt      - Heavy CPU usage"
	@echo "  tests/data/short_burst.txt        - Many quick processes"
	@echo "  tests/data/starvation_test.txt    - Priority starvation test"
	@echo "  tests/data/convoy_effect.txt      - Convoy effect demonstration"
	@echo "  tests/data/round_robin_optimal.txt - Round Robin optimal case"

# Declare phony targets
.PHONY: all clean rebuild run-all test-all test-basic test-workload test-starvation test-custom run-fcfs run-sjf run-priority run-rr debug release install tree info help