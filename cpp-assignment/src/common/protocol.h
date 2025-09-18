#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <chrono>

namespace Threads {

// Command types sent from CLI to daemon
enum class CommandType {
    INSERT,
    DELETE, 
    FIND,
    PRINT_ALL,
    DELETE_ALL,
    EXIT,
    INVALID
};

// Response types sent from daemon to CLI  
enum class ResponseType {
    SUCCESS,
    ERROR,
    DATA
};

// Protocol constants
const std::string SOCKET_PATH = "/tmp/threads_b_daemon.sock";
const size_t MAX_MESSAGE_SIZE = 4096;
const char MESSAGE_DELIMITER = '\n';

// Command parsing and formatting
class Protocol {
public:
    // Parse incoming command string into type and parameter
    static CommandType parseCommand(const std::string& message, int& number);
    
    // Format response messages
    static std::string formatSuccessResponse(const std::string& data = "");
    static std::string formatErrorResponse(const std::string& error);
    static std::string formatDataResponse(const std::vector<std::pair<int, uint64_t>>& numbers);
    
    // Utility functions
    static bool isValidNumber(const std::string& str, int& number);
    static std::string commandTypeToString(CommandType type);
    static uint64_t timestampToUnix(const std::chrono::system_clock::time_point& tp);
};

// Exception types for protocol errors
class ProtocolException : public std::exception {
private:
    std::string message_;
    
public:
    explicit ProtocolException(const std::string& message) : message_(message) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

} // namespace Threads
