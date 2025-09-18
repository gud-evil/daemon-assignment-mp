#include "cli_interface.h"
#include <iostream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <cstdlib>

namespace Threads {

CLIInterface::CLIInterface(const std::string& socket_path)
    : client_(std::make_unique<IPCClient>(socket_path))
    , running_(false) {
}

int CLIInterface::run() {
    std::cout << "=== Threads CLI Client ===\n\n";
    
    // Connect to daemon
    if (!connectToDaemon()) {
        return 1;
    }
    
    std::cout << "Successfully connected to daemon!\n\n";
    
    running_ = true;
    
    while (running_) {
        displayMenu();
        
        int choice = getMenuChoice();
        if (choice == 0) {
            displayError("Invalid choice. Please enter 1-6.");
            continue;
        }
        
        handleMenuChoice(choice);
        
        if (choice != 6) { // Don't wait after exit
            std::cout << "\nPress Enter to continue...";
            waitForEnter();
            clearScreen();
        }
    }
    
    return 0;
}

bool CLIInterface::connectToDaemon() {
    std::cout << "Connecting to daemon at: " << client_->getSocketPath() << "\n";
    
    if (!client_->connect()) {
        displayError("Failed to connect to daemon. Is the daemon running?");
        return false;
    }
    
    return true;
}

void CLIInterface::displayMenu() {
    std::cout << "╔════════════════════════════════════╗\n";
    std::cout << "║           Threads CLI              ║\n";
    std::cout << "╠════════════════════════════════════╣\n";
    std::cout << "║  1. Insert a number                ║\n";
    std::cout << "║  2. Delete a number                ║\n";
    std::cout << "║  3. Print all numbers              ║\n";
    std::cout << "║  4. Delete all numbers             ║\n";
    std::cout << "║  5. Find a number                  ║\n";
    std::cout << "║  6. Exit                           ║\n";
    std::cout << "╚════════════════════════════════════╝\n\n";
    std::cout << "Please enter your choice (1-6): ";
}

void CLIInterface::handleMenuChoice(int choice) {
    switch (choice) {
        case 1:
            handleInsertNumber();
            break;
        case 2:
            handleDeleteNumber();
            break;
        case 3:
            handlePrintAll();
            break;
        case 4:
            handleDeleteAll();
            break;
        case 5:
            handleFindNumber();
            break;
        case 6:
            handleExit();
            break;
        default:
            displayError("Invalid choice");
            break;
    }
}

void CLIInterface::handleInsertNumber() {
    int number;
    if (getValidNumber("Enter a positive integer to insert: ", number)) {
        std::string response = client_->insertNumber(number);
        processResponse(response);
    }
}

void CLIInterface::handleDeleteNumber() {
    int number;
    if (getValidNumber("Enter a positive integer to delete: ", number)) {
        std::string response = client_->deleteNumber(number);
        processResponse(response);
    }
}

void CLIInterface::handlePrintAll() {
    std::cout << "Fetching all numbers...\n\n";
    std::string response = client_->printAllNumbers();
    
    if (response.substr(0, 4) == "DATA") {
        displayNumbers(response);
    } else {
        processResponse(response);
    }
}

void CLIInterface::handleDeleteAll() {
    std::cout << "Are you sure you want to delete ALL numbers? (y/N): ";
    std::string confirm;
    std::getline(std::cin, confirm);
    
    if (confirm == "y" || confirm == "Y" || confirm == "yes" || confirm == "YES") {
        std::string response = client_->deleteAllNumbers();
        processResponse(response);
    } else {
        std::cout << "Operation cancelled.\n";
    }
}

void CLIInterface::handleFindNumber() {
    int number;
    if (getValidNumber("Enter a positive integer to find: ", number)) {
        std::string response = client_->findNumber(number);
        processResponse(response);
    }
}

void CLIInterface::handleExit() {
    std::cout << "Disconnecting from daemon...\n";
    std::string response = client_->exitConnection();
    processResponse(response);
    running_ = false;
    std::cout << "\nGoodbye!\n";
}

bool CLIInterface::getValidNumber(const std::string& prompt, int& number) {
    std::string input;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        // Check for empty input
        if (input.empty()) {
            displayError("Please enter a number.");
            continue;
        }
        
        // Check if all characters are digits
        bool valid = true;
        for (char c : input) {
            if (!std::isdigit(c)) {
                valid = false;
                break;
            }
        }
        
        if (!valid) {
            displayError("Please enter only positive integers (digits only).");
            continue;
        }
        
        try {
            long long temp = std::stoll(input);
            if (temp <= 0) {
                displayError("Please enter a positive integer (greater than 0).");
                continue;
            }
            if (temp > std::numeric_limits<int>::max()) {
                displayError("Number too large. Please enter a smaller number.");
                continue;
            }
            
            number = static_cast<int>(temp);
            return true;
            
        } catch (const std::exception&) {
            displayError("Invalid number. Please try again.");
            continue;
        }
    }
}

int CLIInterface::getMenuChoice() {
    std::string input;
    std::getline(std::cin, input);
    
    if (input.length() == 1 && input[0] >= '1' && input[0] <= '6') {
        return input[0] - '0';
    }
    
    return 0; // Invalid choice
}

void CLIInterface::processResponse(const std::string& response) {
    if (response.substr(0, 7) == "SUCCESS") {
        std::string message = response.substr(7);
        if (!message.empty() && message[0] == ' ') {
            message = message.substr(1); // Remove leading space
        }
        displaySuccess(message.empty() ? "Operation completed successfully" : message);
    } else if (response.substr(0, 5) == "ERROR") {
        std::string message = response.substr(5);
        if (!message.empty() && message[0] == ' ') {
            message = message.substr(1); // Remove leading space
        }
        displayError(message.empty() ? "Unknown error occurred" : message);
    } else {
        std::cout << "Response: " << response << std::endl;
    }
}

void CLIInterface::displayNumbers(const std::string& response) {
    // Parse DATA response: "DATA <count> <num1> <ts1> <num2> <ts2> ..."
    std::istringstream iss(response);
    std::string data_tag;
    int count;
    
    if (!(iss >> data_tag >> count) || data_tag != "DATA") {
        displayError("Invalid response format");
        return;
    }
    
    if (count == 0) {
        std::cout << "No numbers stored.\n";
        return;
    }
    
    std::cout << "Stored numbers (" << count << " total):\n";
    std::cout << "┌──────────────┬───────────────────────────┐\n";
    std::cout << "│    Number    │      Timestamp            │\n";
    std::cout << "├──────────────┼───────────────────────────┤\n";
    
    for (int i = 0; i < count; ++i) {
        int number;
        uint64_t timestamp;
        
        if (!(iss >> number >> timestamp)) {
            displayError("Error parsing number data");
            return;
        }
        
        // Convert timestamp to readable format
        std::time_t time = static_cast<std::time_t>(timestamp);
        std::string time_str = std::ctime(&time);
        time_str.pop_back(); // Remove newline
        
        std::cout << "│" << std::setw(12) << number << "  │ " << time_str << "  │\n";
    }
    
    std::cout << "└──────────────┴───────────────────────────┘\n";
}

void CLIInterface::waitForEnter() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void CLIInterface::clearScreen() {
    // Simple screen clear - works on most terminals
    std::cout << "\033[2J\033[1;1H" << std::flush;
}

void CLIInterface::displayError(const std::string& message) {
    std::cout << "❌ Error: " << message << std::endl;
}

void CLIInterface::displaySuccess(const std::string& message) {
    std::cout << "✅ " << message << std::endl;
}

} // namespace Threads
