#include "ipc_server.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <algorithm>

namespace Threads {

IPCServer::IPCServer(NumberStore& store, const std::string& socket_path)
    : socket_path_(socket_path)
    , server_socket_(-1)
    , store_(store)
    , running_(false) {
}

IPCServer::~IPCServer() {
    stop();
}

bool IPCServer::start() {
    if (running_) {
        std::cerr << "Server is already running\n";
        return false;
    }
    
    if (!initializeSocket()) {
        std::cerr << "Failed to initialize socket\n";
        return false;
    }
    
    running_ = true;
    std::cout << "Server started on socket: " << socket_path_ << std::endl;
    return true;
}

void IPCServer::stop() {
    if (!running_) {
        return;
    }
    
    running_ = false;
    
    // Close server socket to break accept() loop
    if (server_socket_ >= 0) {
        close(server_socket_);
        server_socket_ = -1;
    }
    
    // Wait for all client threads to finish
    joinAllThreads();
    
    // Cleanup socket file
    cleanupSocket();
    
    std::cout << "Server stopped\n";
}

void IPCServer::run() {
    if (!running_) {
        std::cerr << "Server not started. Call start() first.\n";
        return;
    }
    
    std::cout << "Server listening for connections...\n";
    
    while (running_) {
        struct sockaddr_un client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int client_socket = accept(server_socket_, 
                                 (struct sockaddr*)&client_addr, 
                                 &client_len);
        
        if (client_socket < 0) {
            if (running_) {
                perror("accept failed");
            }
            break;
        }
        
        // Spawn new thread for this client
        std::lock_guard<std::mutex> lock(threads_mutex_);
        client_threads_.emplace_back(&IPCServer::handleClient, this, client_socket);
        
        // Periodically clean up finished threads
        cleanupFinishedThreads();
    }
}

void IPCServer::handleClient(int client_socket) {
    std::cout << "New client connected (socket: " << client_socket << ")\n";
    
    std::string command_buffer;
    
    while (running_) {
        // Receive command from client
        if (!receiveCommand(client_socket, command_buffer)) {
            break; // Client disconnected or error
        }
        
        // Parse command
        int number = 0;
        CommandType command = Protocol::parseCommand(command_buffer, number);
        
        // Process command
        std::string response = processCommand(command, number);
        
        // Send response
        if (!sendResponse(client_socket, response)) {
            break; // Send failed
        }
        
        // Exit command closes connection
        if (command == CommandType::EXIT) {
            break;
        }
    }
    
    close(client_socket);
    std::cout << "Client disconnected (socket: " << client_socket << ")\n";
}

std::string IPCServer::processCommand(CommandType command, int number) {
    try {
        switch (command) {
            case CommandType::INSERT: {
                bool success = store_.insert(number);
                if (success) {
                    return Protocol::formatSuccessResponse("Number " + std::to_string(number) + " inserted");
                } else {
                    return Protocol::formatErrorResponse("Number already exists");
                }
            }
            
            case CommandType::DELETE: {
                bool success = store_.remove(number);
                if (success) {
                    return Protocol::formatSuccessResponse("Number " + std::to_string(number) + " deleted");
                } else {
                    return Protocol::formatErrorResponse("Number not found");
                }
            }
            
            case CommandType::FIND: {
                bool exists = store_.contains(number);
                if (exists) {
                    return Protocol::formatSuccessResponse("Number " + std::to_string(number) + " exists");
                } else {
                    return Protocol::formatSuccessResponse("Number " + std::to_string(number) + " does not exist");
                }
            }
            
            case CommandType::PRINT_ALL: {
                auto numbers = store_.getAllSorted();
                return Protocol::formatDataResponse(numbers);
            }
            
            case CommandType::DELETE_ALL: {
                store_.clear();
                return Protocol::formatSuccessResponse("All numbers deleted");
            }
            
            case CommandType::EXIT: {
                return Protocol::formatSuccessResponse("Goodbye");
            }
            
            case CommandType::INVALID:
            default: {
                return Protocol::formatErrorResponse("Invalid command format");
            }
        }
    } catch (const std::exception& e) {
        return Protocol::formatErrorResponse("Internal error: " + std::string(e.what()));
    }
}

bool IPCServer::initializeSocket() {
    // Create Unix domain socket
    server_socket_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_socket_ < 0) {
        perror("socket creation failed");
        return false;
    }
    
    // Remove existing socket file if it exists
    unlink(socket_path_.c_str());
    
    // Setup socket address
    struct sockaddr_un server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, socket_path_.c_str(), 
            sizeof(server_addr.sun_path) - 1);
    
    // Bind socket
    if (bind(server_socket_, (struct sockaddr*)&server_addr, 
             sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_socket_);
        server_socket_ = -1;
        return false;
    }
    
    // Listen for connections
    if (listen(server_socket_, 10) < 0) {
        perror("listen failed");
        close(server_socket_);
        server_socket_ = -1;
        return false;
    }
    
    return true;
}

void IPCServer::cleanupSocket() {
    if (server_socket_ >= 0) {
        close(server_socket_);
        server_socket_ = -1;
    }
    
    // Remove socket file
    unlink(socket_path_.c_str());
}

bool IPCServer::sendResponse(int client_socket, const std::string& response) {
    ssize_t bytes_sent = send(client_socket, response.c_str(), response.length(), 0);
    return bytes_sent == static_cast<ssize_t>(response.length());
}

bool IPCServer::receiveCommand(int client_socket, std::string& command) {
    char buffer[MAX_MESSAGE_SIZE];
    ssize_t bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_received <= 0) {
        return false; // Connection closed or error
    }
    
    buffer[bytes_received] = '\0';
    command = std::string(buffer);
    
    // Remove trailing newline if present
    if (!command.empty() && command.back() == '\n') {
        command.pop_back();
    }
    
    return true;
}

void IPCServer::cleanupFinishedThreads() {
    // Remove finished threads (not implemented for simplicity in 1-day scope)
    // In production, would use detached threads or a thread pool
}

void IPCServer::joinAllThreads() {
    std::lock_guard<std::mutex> lock(threads_mutex_);
    
    for (auto& thread : client_threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    client_threads_.clear();
}

} // namespace Threads
