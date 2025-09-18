#pragma once

#include "../common/protocol.h"
#include <string>

namespace Threads {

/**
 * IPC Client for communicating with the daemon via Unix domain sockets.
 */
class IPCClient {
private:
    std::string socket_path_;
    int client_socket_;
    bool connected_;

public:
    /**
     * Constructor
     * @param socket_path Path to Unix socket (default from protocol)
     */
    explicit IPCClient(const std::string& socket_path = SOCKET_PATH);
    
    /**
     * Destructor - automatically disconnects
     */
    ~IPCClient();
    
    // Delete copy and move constructors/operators
    IPCClient(const IPCClient&) = delete;
    IPCClient& operator=(const IPCClient&) = delete;
    IPCClient(IPCClient&&) = delete;
    IPCClient& operator=(IPCClient&&) = delete;
    
    /**
     * Connect to the daemon.
     * @return true if connected successfully, false on error
     */
    bool connect();
    
    /**
     * Disconnect from the daemon.
     */
    void disconnect();
    
    /**
     * Check if currently connected to daemon.
     * @return true if connected, false otherwise
     */
    bool isConnected() const { return connected_; }
    
    /**
     * Send a command to the daemon and receive response.
     * @param command Command string to send
     * @return Response from daemon, empty on error
     */
    std::string sendCommand(const std::string& command);
    
    /**
     * Send INSERT command.
     * @param number Number to insert
     * @return Response from daemon
     */
    std::string insertNumber(int number);
    
    /**
     * Send DELETE command.
     * @param number Number to delete
     * @return Response from daemon
     */
    std::string deleteNumber(int number);
    
    /**
     * Send FIND command.
     * @param number Number to find
     * @return Response from daemon
     */
    std::string findNumber(int number);
    
    /**
     * Send PRINT_ALL command.
     * @return Response from daemon with all numbers
     */
    std::string printAllNumbers();
    
    /**
     * Send DELETE_ALL command.
     * @return Response from daemon
     */
    std::string deleteAllNumbers();
    
    /**
     * Send EXIT command.
     * @return Response from daemon
     */
    std::string exitConnection();
    
    /**
     * Get the socket path being used.
     * @return Socket path string
     */
    const std::string& getSocketPath() const { return socket_path_; }

private:
    /**
     * Send raw message to daemon.
     * @param message Message to send
     * @return true if sent successfully, false on error
     */
    bool sendMessage(const std::string& message);
    
    /**
     * Receive response from daemon.
     * @param response Output buffer for response
     * @return true if received successfully, false on error
     */
    bool receiveResponse(std::string& response);
};

} // namespace Threads
