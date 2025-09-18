#include "ipc_client.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

namespace Threads {

IPCClient::IPCClient(const std::string& socket_path)
    : socket_path_(socket_path)
    , client_socket_(-1)
    , connected_(false) {
}

IPCClient::~IPCClient() {
    disconnect();
}

bool IPCClient::connect() {
    if (connected_) {
        return true; // Already connected
    }
    
    // Create socket
    client_socket_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (client_socket_ < 0) {
        perror("socket creation failed");
        return false;
    }
    
    // Setup server address
    struct sockaddr_un server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, socket_path_.c_str(), 
            sizeof(server_addr.sun_path) - 1);
    
    // Connect to server
    if (::connect(client_socket_, (struct sockaddr*)&server_addr, 
                sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(client_socket_);
        client_socket_ = -1;
        return false;
    }
    
    connected_ = true;
    return true;
}

void IPCClient::disconnect() {
    if (!connected_) {
        return;
    }
    
    if (client_socket_ >= 0) {
        close(client_socket_);
        client_socket_ = -1;
    }
    
    connected_ = false;
}

std::string IPCClient::sendCommand(const std::string& command) {
    if (!connected_) {
        return "ERROR Not connected to daemon";
    }
    
    // Send command
    if (!sendMessage(command + "\n")) {
        return "ERROR Failed to send command";
    }
    
    // Receive response
    std::string response;
    if (!receiveResponse(response)) {
        return "ERROR Failed to receive response";
    }
    
    return response;
}

std::string IPCClient::insertNumber(int number) {
    return sendCommand("INSERT " + std::to_string(number));
}

std::string IPCClient::deleteNumber(int number) {
    return sendCommand("DELETE " + std::to_string(number));
}

std::string IPCClient::findNumber(int number) {
    return sendCommand("FIND " + std::to_string(number));
}

std::string IPCClient::printAllNumbers() {
    return sendCommand("PRINT_ALL");
}

std::string IPCClient::deleteAllNumbers() {
    return sendCommand("DELETE_ALL");
}

std::string IPCClient::exitConnection() {
    std::string response = sendCommand("EXIT");
    disconnect(); // Close connection after EXIT
    return response;
}

bool IPCClient::sendMessage(const std::string& message) {
    ssize_t bytes_sent = send(client_socket_, message.c_str(), message.length(), 0);
    return bytes_sent == static_cast<ssize_t>(message.length());
}

bool IPCClient::receiveResponse(std::string& response) {
    char buffer[MAX_MESSAGE_SIZE];
    ssize_t bytes_received = recv(client_socket_, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_received <= 0) {
        return false;
    }
    
    buffer[bytes_received] = '\0';
    response = std::string(buffer);
    
    // Remove trailing newline if present
    if (!response.empty() && response.back() == '\n') {
        response.pop_back();
    }
    
    return true;
}

} // namespace Threads
