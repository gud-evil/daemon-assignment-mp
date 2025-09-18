#!/bin/bash

# Threads Integration Test Script - NEW VERSION
# Tests the daemon-CLI system functionality using working automation approach
# Integrates the timing-based input method from simple_automate.sh

set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build"
DAEMON_BIN="$BUILD_DIR/threads-daemon"
CLI_BIN="$BUILD_DIR/threads-cli"
TEST_SOCKET="/tmp/threads_test.sock"
DAEMON_PID=""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Logging functions
log_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

log_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

log_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Cleanup function
cleanup() {
    log_info "Cleaning up test environment..."
    
    if [ -n "$DAEMON_PID" ] && kill -0 "$DAEMON_PID" 2>/dev/null; then
        log_info "Stopping daemon (PID: $DAEMON_PID)"
        kill "$DAEMON_PID"
        wait "$DAEMON_PID" 2>/dev/null || true
    fi
    
    if [ -S "$TEST_SOCKET" ]; then
        rm -f "$TEST_SOCKET"
    fi
    
    log_info "Cleanup complete"
}

# Set trap for cleanup on exit
trap cleanup EXIT INT TERM

# Check if binaries exist
check_binaries() {
    log_info "Checking if binaries exist..."
    
    if [ ! -f "$DAEMON_BIN" ]; then
        log_error "Daemon binary not found: $DAEMON_BIN"
        log_info "Run 'make' to build the project first"
        exit 1
    fi
    
    if [ ! -f "$CLI_BIN" ]; then
        log_error "CLI binary not found: $CLI_BIN"
        log_info "Run 'make' to build the project first"
        exit 1
    fi
    
    log_success "Binaries found"
}

# Start daemon for testing
start_daemon() {
    log_info "Starting daemon with test socket: $TEST_SOCKET"
    
    # Remove existing socket if it exists
    rm -f "$TEST_SOCKET"
    
    # Start daemon in background
    "$DAEMON_BIN" "$TEST_SOCKET" > /dev/null 2>&1 &
    DAEMON_PID=$!
    
    # Give daemon time to start
    sleep 1
    
    # Check if daemon is running
    if ! kill -0 "$DAEMON_PID" 2>/dev/null; then
        log_error "Failed to start daemon"
        exit 1
    fi
    
    # Check if socket was created
    local timeout=5
    local count=0
    while [ $count -lt $timeout ] && [ ! -S "$TEST_SOCKET" ]; do
        sleep 1
        count=$((count + 1))
    done
    
    if [ ! -S "$TEST_SOCKET" ]; then
        log_error "Daemon socket not created: $TEST_SOCKET"
        exit 1
    fi
    
    log_success "Daemon started (PID: $DAEMON_PID)"
}

# NEW: Test CLI command using timing-based input (working method)
test_cli_automation() {
    local description="$1"
    local expected_pattern="$2"
    shift 2
    local commands=("$@")
    
    log_info "Testing: $description"
    
    # Create a temporary file to capture output
    local temp_output=$(mktemp)
    
    # Build the input sequence with timing
    {
        for cmd in "${commands[@]}"; do
            if [[ "$cmd" == "sleep:"* ]]; then
                # Extract sleep duration (e.g., "sleep:0.5")
                local sleep_duration="${cmd#sleep:}"
                sleep "$sleep_duration"
            else
                echo "$cmd"
                sleep 0.1  # Small delay after each input
            fi
        done
    } | "$CLI_BIN" "$TEST_SOCKET" > "$temp_output" 2>&1
    
    # Check if the expected pattern is found in output
    if grep -q "$expected_pattern" "$temp_output"; then
        log_success "$description - PASSED"
        rm -f "$temp_output"
        return 0
    else
        log_error "$description - FAILED"
        log_error "Expected pattern: $expected_pattern"
        log_error "Actual output (last 5 lines):"
        tail -5 "$temp_output" | sed 's/^/    /'
        rm -f "$temp_output"
        return 1
    fi
}

# Run comprehensive automation test (integrating simple_automate.sh approach)
run_comprehensive_automation() {
    log_info "Running comprehensive automation test..."
    
    local temp_output=$(mktemp)
    
    log_info "Executing full CLI automation sequence..."
    
    # Run the full automation sequence
    {
        echo "1"           # Insert number
        sleep 0.1
        echo "42001"       # The number to insert
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "5"           # Find number
        sleep 0.1
        echo "42001"       # The number to find
        sleep 0.1
        echo ""            # Press Enter to continue  
        sleep 0.5
        
        echo "3"           # Print all numbers
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "1"           # Insert another number
        sleep 0.1
        echo "100"         # The number to insert
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "5"           # Find the second number
        sleep 0.1
        echo "100"         # The number to find
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "2"           # Delete a number
        sleep 0.1
        echo "42001"       # The number to delete
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "5"           # Try to find deleted number
        sleep 0.1
        echo "42001"       # Should not exist now
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "3"           # Print remaining numbers
        sleep 0.1
        echo ""            # Press Enter to continue
        sleep 0.5
        
        echo "6"           # Exit
        
    } | "$CLI_BIN" "$TEST_SOCKET" > "$temp_output" 2>&1
    
    # Check results
    local success_count=0
    local total_tests=8
    
    # Test 1: Number 42001 inserted
    if grep -q "Number 42001 inserted" "$temp_output"; then
        log_success "✓ Insert number 42001 - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Insert number 42001 - FAILED"
    fi
    
    # Test 2: Number 42001 found
    if grep -q "Number 42001 exists" "$temp_output"; then
        log_success "✓ Find number 42001 - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Find number 42001 - FAILED"
    fi
    
    # Test 3: Print shows numbers
    if grep -q "Stored numbers" "$temp_output"; then
        log_success "✓ Print all numbers - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Print all numbers - FAILED"
    fi
    
    # Test 4: Number 100 inserted
    if grep -q "Number 100 inserted" "$temp_output"; then
        log_success "✓ Insert number 100 - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Insert number 100 - FAILED"
    fi
    
    # Test 5: Number 100 found
    if grep -q "Number 100 exists" "$temp_output"; then
        log_success "✓ Find number 100 - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Find number 100 - FAILED"
    fi
    
    # Test 6: Number 42001 deleted
    if grep -q "Number 42001 deleted" "$temp_output"; then
        log_success "✓ Delete number 42001 - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Delete number 42001 - FAILED"
    fi
    
    # Test 7: Deleted number not found
    if grep -q "Number 42001 does not exist" "$temp_output"; then
        log_success "✓ Verify number 42001 deleted - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Verify number 42001 deleted - FAILED"
    fi
    
    # Test 8: Final state shows only 100
    if grep -A5 -B5 "Stored numbers" "$temp_output" | grep -q "100"; then
        log_success "✓ Final state verification - PASSED"
        success_count=$((success_count + 1))
    else
        log_error "✗ Final state verification - FAILED"
    fi
    
    # Show summary
    log_info "Comprehensive automation test: $success_count/$total_tests passed"
    
    # Show full output for debugging if needed
    if [ $success_count -lt $total_tests ]; then
        echo
        log_warning "Full output for debugging:"
        echo "================================================"
        cat "$temp_output"
        echo "================================================"
    fi
    
    rm -f "$temp_output"
    return $((total_tests - success_count))
}

# Run individual tests using the new method
run_individual_tests() {
    local tests_passed=0
    local tests_total=0
    
    log_info "Running individual functionality tests..."
    
    # Test 1: Simple insert and exit
    tests_total=$((tests_total + 1))
    if test_cli_automation "Insert number 999" "Number 999 inserted" "1" "999" "" "sleep:0.3" "6"; then
        tests_passed=$((tests_passed + 1))
    fi
    
    # Test 2: Find the inserted number
    tests_total=$((tests_total + 1))
    if test_cli_automation "Find number 999" "Number 999 exists" "5" "999" "" "sleep:0.3" "6"; then
        tests_passed=$((tests_passed + 1))
    fi
    
    # Test 3: Delete the number
    tests_total=$((tests_total + 1))
    if test_cli_automation "Delete number 999" "Number 999 deleted" "2" "999" "" "sleep:0.3" "6"; then
        tests_passed=$((tests_passed + 1))
    fi
    
    # Test 4: Verify number is deleted
    tests_total=$((tests_total + 1))
    if test_cli_automation "Find deleted number 999" "does not exist" "5" "999" "" "sleep:0.3" "6"; then
        tests_passed=$((tests_passed + 1))
    fi
    
    log_info "Individual tests completed: $tests_passed/$tests_total passed"
    return $((tests_total - tests_passed))
}

# Main test execution
main() {
    echo
    echo "=========================================="
    echo "  Threads Integration Test Suite - NEW"
    echo "  Using Working Automation Method"
    echo "=========================================="
    echo
    
    check_binaries
    start_daemon
    
    local total_failures=0
    
    # Run the comprehensive automation test (main integration)
    run_comprehensive_automation
    total_failures=$((total_failures + $?))
    
    echo
    log_info "Running additional individual tests..."
    
    # Run individual tests
    run_individual_tests
    total_failures=$((total_failures + $?))
    
    echo
    echo "=========================================="
    if [ $total_failures -eq 0 ]; then
        log_success "All tests passed! !!!"
        echo "The Threads system is working correctly with the new automation method."
    else
        log_error "$total_failures test(s) failed! ❌"
        echo "Please check the implementation and try again."
    fi
    echo "=========================================="
    echo
    
    exit $total_failures
}

# Run main function
main "$@"
