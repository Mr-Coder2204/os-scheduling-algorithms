#!/bin/bash

# Comprehensive CPU Scheduling Test Runner
# Runs all test scenarios with all algorithms for comparison

echo "======================================================================"
echo "        COMPREHENSIVE CPU SCHEDULING TEST SUITE"
echo "======================================================================"
echo ""

# Check if scheduler executable exists
if [ ! -f "./executables/scheduler" ]; then
    echo "❌ Error: scheduler executable not found!"
    echo "Please run 'make' first to build the project."
    exit 1
fi

# Define colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
PURPLE='\033[0;35m'
NC='\033[0m' # No Color

# Create results directory if it doesn't exist
mkdir -p tests/results

# Arrays of algorithms and test scenarios
declare -A algorithms=(
    ["fcfs"]="First Come First Serve"
    ["sjf"]="Shortest Job First"
    ["priority"]="Priority Scheduling"
    ["rr"]="Round Robin (Time Quantum=2)"
)

declare -A test_scenarios=(
    ["basic_scenario"]="Basic mixed workload test"
    ["high_workload"]="High workload with many processes"
    ["short_burst"]="Many quick processes"
    ["starvation_test"]="Low priority process starvation test"
    ["convoy_effect"]="Convoy effect demonstration"
    ["round_robin_optimal"]="Round Robin optimal case"
)

# Function to run a single test
run_test() {
    local algorithm=$1
    local scenario=$2
    local algo_name=$3
    local scenario_desc=$4
    
    echo -e "${BLUE}┌─────────────────────────────────────────────────────────────────────┐${NC}"
    echo -e "${BLUE}│ Algorithm: ${algo_name}${NC}"
    echo -e "${BLUE}│ Scenario:  ${scenario_desc}${NC}"
    echo -e "${BLUE}└─────────────────────────────────────────────────────────────────────┘${NC}"
    
    # Generate output filename
    local output_file="tests/results/${algorithm}_${scenario}_results.txt"
    
    # Run the test and save results
    if [ "$algorithm" == "rr" ]; then
        ./executables/scheduler -a $algorithm -t 2 -f tests/data/${scenario}.txt > "$output_file" 2>&1
    else
        ./executables/scheduler -a $algorithm -f tests/data/${scenario}.txt > "$output_file" 2>&1
    fi
    
    local exit_code=$?
    
    if [ $exit_code -eq 0 ]; then
        echo -e "${GREEN}✅ Test completed successfully${NC}"
        # Display key metrics from the output
        if grep -q "Analytics:" "$output_file"; then
            echo -e "${PURPLE}📊 Performance Metrics:${NC}"
            grep -A 3 "Analytics:" "$output_file" | tail -3 | sed 's/^/   /'
        fi
        echo -e "📄 Full results saved to: ${output_file}"
    else
        echo -e "${RED}❌ Test failed with exit code: $exit_code${NC}"
        echo -e "📄 Error details saved to: ${output_file}"
    fi
    
    echo ""
}

# Function to generate comparison report
generate_comparison_report() {
    local scenario=$1
    local scenario_desc=$2
    
    echo -e "${YELLOW}📊 Generating comparison report for: ${scenario_desc}${NC}"
    
    local report_file="tests/results/${scenario}_comparison.txt"
    
    {
        echo "======================================================================"
        echo "COMPARISON REPORT: $scenario_desc"
        echo "======================================================================"
        echo ""
        
        for algo in fcfs sjf priority rr; do
            local result_file="tests/results/${algo}_${scenario}_results.txt"
            if [ -f "$result_file" ]; then
                echo "Algorithm: ${algorithms[$algo]}"
                echo "----------------------------------------"
                if grep -q "Analytics:" "$result_file"; then
                    grep -A 3 "Analytics:" "$result_file" | tail -3
                else
                    echo "No analytics data available"
                fi
                echo ""
            fi
        done
        
        echo "======================================================================"
        echo "Analysis Summary:"
        echo "======================================================================"
        echo ""
        
        # Find best waiting time
        local best_waiting=""
        local best_waiting_algo=""
        local best_turnaround=""
        local best_turnaround_algo=""
        local best_cpu=""
        local best_cpu_algo=""
        
        for algo in fcfs sjf priority rr; do
            local result_file="tests/results/${algo}_${scenario}_results.txt"
            if [ -f "$result_file" ] && grep -q "Analytics:" "$result_file"; then
                local waiting=$(grep "Average Waiting Time:" "$result_file" | awk '{print $4}')
                local turnaround=$(grep "Average Turnaround Time:" "$result_file" | awk '{print $4}')
                local cpu=$(grep "CPU Utilization:" "$result_file" | awk '{print $3}' | sed 's/%//')
                
                if [ -n "$waiting" ] && ([ -z "$best_waiting" ] || [ $(echo "$waiting < $best_waiting" | bc 2>/dev/null || echo "0") -eq 1 ]); then
                    best_waiting=$waiting
                    best_waiting_algo=${algorithms[$algo]}
                fi
                
                if [ -n "$turnaround" ] && ([ -z "$best_turnaround" ] || [ $(echo "$turnaround < $best_turnaround" | bc 2>/dev/null || echo "0") -eq 1 ]); then
                    best_turnaround=$turnaround
                    best_turnaround_algo=${algorithms[$algo]}
                fi
                
                if [ -n "$cpu" ] && ([ -z "$best_cpu" ] || [ $(echo "$cpu > $best_cpu" | bc 2>/dev/null || echo "0") -eq 1 ]); then
                    best_cpu=$cpu
                    best_cpu_algo=${algorithms[$algo]}
                fi
            fi
        done
        
        echo "🏆 Best Average Waiting Time: $best_waiting_algo ($best_waiting)"
        echo "🏆 Best Average Turnaround Time: $best_turnaround_algo ($best_turnaround)"
        echo "🏆 Best CPU Utilization: $best_cpu_algo ($best_cpu%)"
        echo ""
        
    } > "$report_file"
    
    echo -e "📄 Comparison report saved to: ${report_file}"
    echo ""
}

# Main execution
echo -e "${GREEN}🚀 Starting comprehensive test suite...${NC}"
echo ""

total_tests=0
passed_tests=0

# Run all combinations of algorithms and scenarios
for scenario in "${!test_scenarios[@]}"; do
    echo -e "${YELLOW}═══════════════════════════════════════════════════════════════════${NC}"
    echo -e "${YELLOW}Testing Scenario: ${test_scenarios[$scenario]}${NC}"
    echo -e "${YELLOW}═══════════════════════════════════════════════════════════════════${NC}"
    echo ""
    
    for algo in "${!algorithms[@]}"; do
        run_test "$algo" "$scenario" "${algorithms[$algo]}" "${test_scenarios[$scenario]}"
        total_tests=$((total_tests + 1))
        
        # Check if test passed (simplified check)
        if [ -f "tests/results/${algo}_${scenario}_results.txt" ] && grep -q "Analytics:" "tests/results/${algo}_${scenario}_results.txt"; then
            passed_tests=$((passed_tests + 1))
        fi
    done
    
    # Generate comparison report for this scenario
    generate_comparison_report "$scenario" "${test_scenarios[$scenario]}"
    
    echo -e "${YELLOW}─────────────────────────────────────────────────────────────────────${NC}"
    echo ""
done

# Final summary
echo -e "${GREEN}═══════════════════════════════════════════════════════════════════${NC}"
echo -e "${GREEN}                    TEST SUITE COMPLETED${NC}"
echo -e "${GREEN}═══════════════════════════════════════════════════════════════════${NC}"
echo ""
echo -e "${BLUE}📊 Test Summary:${NC}"
echo -e "   Total Tests Run: $total_tests"
echo -e "   Passed: $passed_tests"
echo -e "   Failed: $((total_tests - passed_tests))"
echo ""
echo -e "${BLUE}📁 Results Location:${NC}"
echo -e "   Individual Results: tests/results/*_results.txt"
echo -e "   Comparison Reports: tests/results/*_comparison.txt"
echo ""
echo -e "${BLUE}🔍 Quick Analysis:${NC}"
echo -e "   • Check comparison reports for performance insights"
echo -e "   • Look for patterns across different scenarios"
echo -e "   • Consider algorithm suitability for specific workloads"
echo ""

if [ $passed_tests -eq $total_tests ]; then
    echo -e "${GREEN}🎉 All tests passed successfully!${NC}"
    exit 0
else
    echo -e "${YELLOW}⚠️  Some tests failed. Check individual result files for details.${NC}"
    exit 1
fi
