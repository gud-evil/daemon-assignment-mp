#pragma once

#include "ipc_client.h"
#include <memory>
#include <string>

namespace Threads {

/**
 * Command-line interface for interacting with the daemon.
 * Provides menu-driven interaction with input validation.
 */
class CLIInterface {
private:
    std::unique_ptr<IPCClient> client_;
    bool running_;

public:
    /**
     * Constructor
     * @param socket_path Path to daemon socket (optional)
     */
    explicit CLIInterface(const std::string& socket_path = SOCKET_PATH);
    
    /**
     * Destructor
     */
    ~CLIInterface() = default;
    
    // Delete copy and move constructors/operators
    CLIInterface(const CLIInterface&) = delete;
    CLIInterface& operator=(const CLIInterface&) = delete;
    CLIInterface(CLIInterface&&) = delete;
    CLIInterface& operator=(CLIInterface&&) = delete;
    
    /**
     * Start the CLI interface.
     * @return 0 on success, non-zero on error
     */
    int run();

private:
    /**
     * Connect to the daemon.
     * @return true if connected successfully
     */
    bool connectToDaemon();
    
    /**
     * Display the main menu.
     */
    void displayMenu();
    
    /**
     * Handle user menu choice.
     * @param choice User's menu selection
     */
    void handleMenuChoice(int choice);
    
    /**
     * Handle Insert Number option.
     */
    void handleInsertNumber();
    
    /**
     * Handle Delete Number option.
     */
    void handleDeleteNumber();
    
    /**
     * Handle Print All Numbers option.
     */
    void handlePrintAll();
    
    /**
     * Handle Delete All Numbers option.
     */
    void handleDeleteAll();
    
    /**
     * Handle Find Number option.
     */
    void handleFindNumber();
    
    /**
     * Handle Exit option.
     */
    void handleExit();
    
    /**
     * Get and validate integer input from user.
     * @param prompt Prompt to display to user
     * @param number Output parameter for validated number
     * @return true if valid positive integer entered, false otherwise
     */
    bool getValidNumber(const std::string& prompt, int& number);
    
    /**
     * Get menu choice from user.
     * @return Menu choice (1-6), or 0 on invalid input
     */
    int getMenuChoice();
    
    /**
     * Process and display daemon response.
     * @param response Response string from daemon
     */
    void processResponse(const std::string& response);
    
    /**
     * Display formatted numbers from DATA response.
     * @param response DATA response from daemon
     */
    void displayNumbers(const std::string& response);
    
    /**
     * Wait for user to press Enter.
     */
    void waitForEnter();
    
    /**
     * Clear screen (simple implementation).
     */
    void clearScreen();
    
    /**
     * Display error message.
     * @param message Error message to display
     */
    void displayError(const std::string& message);
    
    /**
     * Display success message.
     * @param message Success message to display
     */
    void displaySuccess(const std::string& message);
};

} // namespace Threads
