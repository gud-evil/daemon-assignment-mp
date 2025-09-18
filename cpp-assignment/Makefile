# Threads Daemon-CLI System Makefile
# Project with Unix domain sockets and threading

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -O2 -pthread
DEBUG_FLAGS = -g -DDEBUG -O0
INCLUDES = -Isrc

# Directories
SRC_DIR = src
BUILD_DIR = build
DAEMON_DIR = $(SRC_DIR)/daemon
CLI_DIR = $(SRC_DIR)/cli
COMMON_DIR = $(SRC_DIR)/common

# Source files
COMMON_SOURCES = $(COMMON_DIR)/protocol.cpp
DAEMON_SOURCES = $(DAEMON_DIR)/daemon_main.cpp $(DAEMON_DIR)/number_store.cpp $(DAEMON_DIR)/ipc_server.cpp
CLI_SOURCES = $(CLI_DIR)/cli_main.cpp $(CLI_DIR)/cli_interface.cpp $(CLI_DIR)/ipc_client.cpp

# Object files
COMMON_OBJECTS = $(patsubst $(COMMON_DIR)/%.cpp,$(BUILD_DIR)/common/%.o,$(COMMON_SOURCES))
DAEMON_OBJECTS = $(patsubst $(DAEMON_DIR)/%.cpp,$(BUILD_DIR)/daemon/%.o,$(DAEMON_SOURCES))
CLI_OBJECTS = $(patsubst $(CLI_DIR)/%.cpp,$(BUILD_DIR)/cli/%.o,$(CLI_SOURCES))

# Target binaries
DAEMON_BIN = $(BUILD_DIR)/threads-daemon
CLI_BIN = $(BUILD_DIR)/threads-cli

# Default target
all: $(DAEMON_BIN) $(CLI_BIN)

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: clean all

# Create build directories
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/common
	mkdir -p $(BUILD_DIR)/daemon
	mkdir -p $(BUILD_DIR)/cli

# Build daemon binary
$(DAEMON_BIN): $(DAEMON_OBJECTS) $(COMMON_OBJECTS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ -pthread

# Build CLI binary  
$(CLI_BIN): $(CLI_OBJECTS) $(COMMON_OBJECTS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ -pthread

# Build common object files
$(BUILD_DIR)/common/%.o: $(COMMON_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Build daemon object files
$(BUILD_DIR)/daemon/%.o: $(DAEMON_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Build CLI object files
$(BUILD_DIR)/cli/%.o: $(CLI_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Install targets (for system-wide installation)
install: all
	sudo cp $(DAEMON_BIN) /usr/local/bin/threads-daemon
	sudo cp $(CLI_BIN) /usr/local/bin/threads-cli
	@echo "Installed to /usr/local/bin/"

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/threads-daemon
	sudo rm -f /usr/local/bin/threads-cli

# Test targets
test: all
	@echo "Running integration tests..."
	@bash new_run_tests.sh

# Development helpers
run-daemon: $(DAEMON_BIN)
	./$(DAEMON_BIN)

run-cli: $(CLI_BIN)
	./$(CLI_BIN)

# Show build information
info:
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Daemon sources: $(DAEMON_SOURCES)"
	@echo "CLI sources: $(CLI_SOURCES)"
	@echo "Common sources: $(COMMON_SOURCES)"
	@echo "Build directory: $(BUILD_DIR)"

# Help target
help:
	@echo "Threads Build System"
	@echo "====================="
	@echo ""
	@echo "Targets:"
	@echo "  all          - Build daemon and CLI (default)"
	@echo "  debug        - Build with debug flags"
	@echo "  clean        - Remove build artifacts"
	@echo "  install      - Install binaries system-wide"
	@echo "  uninstall    - Remove installed binaries"
	@echo "  test         - Run integration tests"
	@echo "  run-daemon   - Build and run daemon"
	@echo "  run-cli      - Build and run CLI"
	@echo "  info         - Show build information"
	@echo "  help         - Show this help"
	@echo ""
	@echo "Usage Examples:"
	@echo "  make              # Build everything"
	@echo "  make debug        # Debug build"
	@echo "  make clean all    # Clean rebuild"
	@echo "  make test         # Build and test"


# Dependency tracking (automatic header dependencies)
-include $(DAEMON_OBJECTS:.o=.d)
-include $(CLI_OBJECTS:.o=.d)
-include $(COMMON_OBJECTS:.o=.d)

# Generate dependency files
$(BUILD_DIR)/%.d: %.cpp | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@
