#include "protocol.h"
#include <sstream>
#include <chrono>
#include <algorithm>
#include <cctype>

namespace Threads {

CommandType Protocol::parseCommand(const std::string& message, int& number) {
    // Trim whitespace
    std::string trimmed = message;
    trimmed.erase(0, trimmed.find_first_not_of(" \t\r\n"));
    trimmed.erase(trimmed.find_last_not_of(" \t\r\n") + 1);
    
    if (trimmed.empty()) {
        return CommandType::INVALID;
    }
    
    // Convert to uppercase for case-insensitive comparison
    std::string upper = trimmed;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    
    // Handle commands without parameters
    if (upper == "PRINT_ALL") {
        return CommandType::PRINT_ALL;
    }
    if (upper == "DELETE_ALL") {
        return CommandType::DELETE_ALL;
    }
    if (upper == "EXIT") {
        return CommandType::EXIT;
    }
    
    // Handle commands with number parameter
    std::istringstream iss(upper);
    std::string command;
    std::string numberStr;
    
    if (!(iss >> command >> numberStr)) {
        return CommandType::INVALID;
    }
    
    // Validate the number parameter
    if (!isValidNumber(numberStr, number)) {
        return CommandType::INVALID;
    }
    
    // Check if number is positive
    if (number <= 0) {
        return CommandType::INVALID;
    }
    
    // Match command type
    if (command == "INSERT") {
        return CommandType::INSERT;
    }
    if (command == "DELETE") {
        return CommandType::DELETE;
    }
    if (command == "FIND") {
        return CommandType::FIND;
    }
    
    return CommandType::INVALID;
}

std::string Protocol::formatSuccessResponse(const std::string& data) {
    if (data.empty()) {
        return "SUCCESS\n";
    }
    return "SUCCESS " + data + "\n";
}

std::string Protocol::formatErrorResponse(const std::string& error) {
    return "ERROR " + error + "\n";
}

std::string Protocol::formatDataResponse(const std::vector<std::pair<int, uint64_t>>& numbers) {
    std::ostringstream oss;
    oss << "DATA " << numbers.size();
    
    for (const auto& pair : numbers) {
        oss << " " << pair.first << " " << pair.second;
    }
    
    oss << "\n";
    return oss.str();
}

bool Protocol::isValidNumber(const std::string& str, int& number) {
    if (str.empty()) {
        return false;
    }
    
    // Check if all characters are digits
    for (char c : str) {
        if (!std::isdigit(c)) {
            return false;
        }
    }
    
    try {
        long long temp = std::stoll(str);
        // Check for integer overflow
        if (temp > std::numeric_limits<int>::max() || temp < 1) {
            return false;
        }
        number = static_cast<int>(temp);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string Protocol::commandTypeToString(CommandType type) {
    switch (type) {
        case CommandType::INSERT: return "INSERT";
        case CommandType::DELETE: return "DELETE";
        case CommandType::FIND: return "FIND";
        case CommandType::PRINT_ALL: return "PRINT_ALL";
        case CommandType::DELETE_ALL: return "DELETE_ALL";
        case CommandType::EXIT: return "EXIT";
        case CommandType::INVALID: return "INVALID";
    }
    return "UNKNOWN";
}

uint64_t Protocol::timestampToUnix(const std::chrono::system_clock::time_point& tp) {
    return std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
}

} // namespace Threads
