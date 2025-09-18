#pragma once

#include <map>
#include <mutex>
#include <chrono>
#include <vector>
#include <cstdint>

namespace Threads {

/**
 * Thread-safe storage for positive integers with insertion timestamps.
 * Uses std::map for automatic sorting and duplicate prevention.
 */
class NumberStore {
private:
    // Core data structure: number -> insertion timestamp
    std::map<int, std::chrono::system_clock::time_point> numbers_;
    
    // Mutex for thread-safe access to the map
    mutable std::mutex data_mutex_;

public:
    /**
     * Default constructor - creates empty store
     */
    NumberStore() = default;
    
    /**
     * Destructor - automatic cleanup
     */
    ~NumberStore() = default;
    
    // Delete copy constructor and assignment operator
    NumberStore(const NumberStore&) = delete;
    NumberStore& operator=(const NumberStore&) = delete;
    
    // Delete move constructor and assignment operator  
    NumberStore(NumberStore&&) = delete;
    NumberStore& operator=(NumberStore&&) = delete;
    
    /**
     * Insert a positive integer with current timestamp.
     * @param number Positive integer to insert
     * @return true if inserted successfully, false if number already exists
     */
    bool insert(int number);
    
    /**
     * Remove a number from the store.
     * @param number Number to remove
     * @return true if removed successfully, false if number not found
     */
    bool remove(int number);
    
    /**
     * Check if a number exists in the store.
     * @param number Number to search for
     * @return true if number exists, false otherwise
     */
    bool contains(int number) const;
    
    /**
     * Get all numbers in sorted order with their timestamps.
     * @return Vector of (number, unix_timestamp) pairs sorted by number
     */
    std::vector<std::pair<int, uint64_t>> getAllSorted() const;
    
    /**
     * Clear all numbers from the store.
     */
    void clear();
    
    /**
     * Get the count of stored numbers.
     * @return Number of integers currently stored
     */
    size_t size() const;
    
    /**
     * Check if the store is empty.
     * @return true if no numbers are stored, false otherwise
     */
    bool empty() const;
    
    /**
     * Get statistics about the store.
     * @return String with current statistics
     */
    std::string getStatistics() const;
    
private:
    /**
     * Convert time_point to Unix timestamp.
     * @param tp Time point to convert
     * @return Unix timestamp in seconds
     */
    uint64_t timePointToUnix(const std::chrono::system_clock::time_point& tp) const;
};

} // namespace Threads
