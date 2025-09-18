#pragma once

#include "number_store.h"
#include "../common/protocol.h"
#include <string>
#include <thread>
#include <vector>
#include <atomic>
#include <memory>

namespace Threads {

/**
 * IPC Server using Unix domain sockets to handle multiple CLI clients.
 * Spawns a new thread for each connected client.
 */
class IPCServer {
private:
    std::string socket_path_;
    int server_socket_;
    NumberStore& store_;
    std::atomic<bool> running_;
    std::vector<std::thread> client_threads_;
    std::mutex threads_mutex_;

public:
    /**
     * Constructor
     * @param store Reference to the number store to manage
     * @param socket_path Path to Unix socket (default from protocol)
     */
    explicit IPCServer(NumberStore& store, 
                      const std::string& socket_path = SOCKET_PATH);
    
    /**
     * Destructor - automatically stops server and cleans up
     */
    ~IPCServer();
    
    // Delete copy and move constructors/operators
    IPCServer(const IPCServer&) = delete;
    IPCServer& operator=(const IPCServer&) = delete;
    IPCServer(IPCServer&&) = delete;
    IPCServer& operator=(IPCServer&&) = delete;
    
    /**
     * Start the server and bind to socket.
     * @return true if server started successfully, false on error
     */
    bool start();
    
    /**
     * Stop the server and cleanup resources.
     */
    void stop();
    
    /**
     * Main server loop - accepts client connections.
     * Blocks until stop() is called or an error occurs.
     */
    void run();
    
    /**
     * Check if server is currently running.
     * @return true if running, false otherwise
     */
    bool isRunning() const { return running_; }
    
    /**
     * Get the socket path being used.
     * @return Socket path string
     */
    const std::string& getSocketPath() const { return socket_path_; }

private:
    /**
     * Handle a single client connection in its own thread.
     * @param client_socket Socket file descriptor for the client
     */
    void handleClient(int client_socket);
    
    /**
     * Process a single command from a client.
     * @param command Command type
     * @param number Parameter number (if applicable)
     * @return Response string to send back to client
     */
    std::string processCommand(CommandType command, int number);
    
    /**
     * Initialize the Unix domain socket.
     * @return true on success, false on failure
     */
    bool initializeSocket();
    
    /**
     * Cleanup socket file and close file descriptor.
     */
    void cleanupSocket();
    
    /**
     * Send response to client socket.
     * @param client_socket Client socket file descriptor
     * @param response Response string to send
     * @return true if sent successfully, false on error
     */
    bool sendResponse(int client_socket, const std::string& response);
    
    /**
     * Receive command from client socket.
     * @param client_socket Client socket file descriptor  
     * @param command Output buffer for received command
     * @return true if received successfully, false on error or disconnect
     */
    bool receiveCommand(int client_socket, std::string& command);
    
    /**
     * Clean up finished client threads.
     */
    void cleanupFinishedThreads();
    
    /**
     * Wait for all client threads to finish.
     */
    void joinAllThreads();
};

} // namespace Threads
