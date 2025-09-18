#include "ipc_server.h"
#include "number_store.h"
#include "../common/protocol.h"
#include <iostream>
#include <csignal>
#include <memory>
#include <atomic>

namespace Threads {

// Global server instance for signal handling
std::unique_ptr<IPCServer> g_server;
std::atomic<bool> g_shutdown_requested(false);

/**
 * Signal handler for graceful shutdown
 */
void signalHandler(int signal) {
    std::cout << "\nReceived signal " << signal << ", shutting down gracefully...\n";
    g_shutdown_requested = true;
    
    if (g_server) {
        g_server->stop();
    }
}

/**
 * Setup signal handlers for graceful shutdown
 */
void setupSignalHandlers() {
    signal(SIGINT, signalHandler);   // Ctrl+C
    signal(SIGTERM, signalHandler);  // Terminate
    signal(SIGPIPE, SIG_IGN);       // Ignore broken pipe
}

/**
 * Print usage information
 */
void printUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [socket_path]\n";
    std::cout << "  socket_path: Path to Unix domain socket (optional)\n";
    std::cout << "               Default: " << SOCKET_PATH << "\n";
    std::cout << "\nCommands to control daemon:\n";
    std::cout << "  - Send SIGINT (Ctrl+C) or SIGTERM for graceful shutdown\n";
}

} // namespace Threads

int main(int argc, char* argv[]) {
    using namespace Threads;
    
    std::cout << "=== Threads Daemon Starting ===\n";
    
    // Parse command line arguments
    std::string socket_path = SOCKET_PATH;
    if (argc > 1) {
        socket_path = argv[1];
    }
    
    if (argc > 2) {
        std::cerr << "Too many arguments\n";
        printUsage(argv[0]);
        return 1;
    }
    
    // Show help if requested
    if (argc == 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
        printUsage(argv[0]);
        return 0;
    }
    
    try {
        // Setup signal handlers
        setupSignalHandlers();
        
        // Create number store
        NumberStore store;
        std::cout << "Number store initialized\n";
        
        // Create and start server
        g_server = std::make_unique<IPCServer>(store, socket_path);
        
        if (!g_server->start()) {
            std::cerr << "Failed to start server\n";
            return 1;
        }
        
        std::cout << "Daemon ready to accept connections\n";
        std::cout << "Socket path: " << socket_path << "\n";
        std::cout << "Press Ctrl+C to shutdown gracefully\n";
        
        // Main server loop
        g_server->run();
        
        std::cout << "Server finished running\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred\n";
        return 1;
    }
    
    std::cout << "=== Threads Daemon Shutdown Complete ===\n";
    return 0;
}
