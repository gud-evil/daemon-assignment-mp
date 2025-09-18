#pragma once

#include <string>
#include <chrono>
#include <limits>

namespace Threads {

// Utility functions shared across the project
class Utils {
public:
    // Socket utilities
    static bool setSocketTimeout(int socket, int timeout_seconds);
    static bool setSocketNonBlocking(int socket, bool non_blocking);
    
    // String utilities  
    static std::string trim(const std::string& str);
    static std::vector<std::string> split(const std::string& str, char delimiter);
    
    // Time utilities
    static std::string formatTimestamp(const std::chrono::system_clock::time_point& tp);
    static std::chrono::system_clock::time_point getCurrentTime();
    
    // Validation utilities
    static bool isPositiveInteger(const std::string& str);
    static bool isValidSocketPath(const std::string& path);
    
    // Cleanup utilities
    static void cleanupSocket(const std::string& socket_path);
    static void safeClose(int& fd);
};

// RAII Socket wrapper for automatic cleanup
class SocketRAII {
private:
    int socket_fd_;
    
public:
    explicit SocketRAII(int fd = -1) : socket_fd_(fd) {}
    ~SocketRAII() { 
        if (socket_fd_ >= 0) {
            close(socket_fd_);
        }
    }
    
    // Move constructor and assignment
    SocketRAII(SocketRAII&& other) noexcept : socket_fd_(other.socket_fd_) {
        other.socket_fd_ = -1;
    }
    
    SocketRAII& operator=(SocketRAII&& other) noexcept {
        if (this != &other) {
            if (socket_fd_ >= 0) {
                close(socket_fd_);
            }
            socket_fd_ = other.socket_fd_;
            other.socket_fd_ = -1;
        }
        return *this;
    }
    
    // Delete copy constructor and assignment
    SocketRAII(const SocketRAII&) = delete;
    SocketRAII& operator=(const SocketRAII&) = delete;
    
    // Accessors
    int get() const { return socket_fd_; }
    int release() {
        int temp = socket_fd_;
        socket_fd_ = -1;
        return temp;
    }
    void reset(int fd = -1) {
        if (socket_fd_ >= 0) {
            close(socket_fd_);
        }
        socket_fd_ = fd;
    }
    
    bool isValid() const { return socket_fd_ >= 0; }
};

} // namespace Threads
