#include "cli_interface.h"
#include "../common/protocol.h"
#include <iostream>
#include <cstring>

/**
 * Print usage information
 */
void printUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [socket_path]\n";
    std::cout << "  socket_path: Path to daemon Unix domain socket (optional)\n";
    std::cout << "               Default: " << Threads::SOCKET_PATH << "\n\n";
    std::cout << "Description:\n";
    std::cout << "  Interactive CLI client for the Threads daemon.\n";
    std::cout << "  Allows you to:\n";
    std::cout << "    - Insert positive integers\n";
    std::cout << "    - Delete integers\n";
    std::cout << "    - Find integers\n";
    std::cout << "    - Print all stored integers with timestamps\n";
    std::cout << "    - Clear all stored integers\n\n";
    std::cout << "Note: Make sure the daemon is running before starting the CLI.\n";
}

int main(int argc, char* argv[]) {
    // Parse command line arguments
    std::string socket_path = Threads::SOCKET_PATH;
    
    if (argc > 2) {
        std::cerr << "Too many arguments\n";
        printUsage(argv[0]);
        return 1;
    }
    
    if (argc == 2) {
        if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
            printUsage(argv[0]);
            return 0;
        }
        socket_path = argv[1];
    }
    
    try {
        // Create and run CLI interface
        Threads::CLIInterface cli(socket_path);
        return cli.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred\n";
        return 1;
    }
}
