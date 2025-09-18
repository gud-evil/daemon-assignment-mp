#include "number_store.h"
#include <sstream>
#include <algorithm>

namespace Threads {

bool NumberStore::insert(int number) {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    // Check if number already exists
    if (numbers_.find(number) != numbers_.end()) {
        return false; // Duplicate not allowed
    }
    
    // Insert with current timestamp
    auto now = std::chrono::system_clock::now();
    numbers_[number] = now;
    
    return true;
}

bool NumberStore::remove(int number) {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    auto it = numbers_.find(number);
    if (it == numbers_.end()) {
        return false; // Number not found
    }
    
    numbers_.erase(it);
    return true;
}

bool NumberStore::contains(int number) const {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    return numbers_.find(number) != numbers_.end();
}

std::vector<std::pair<int, uint64_t>> NumberStore::getAllSorted() const {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    std::vector<std::pair<int, uint64_t>> result;
    result.reserve(numbers_.size());
    
    // Map is already sorted by key, so we can iterate in order
    for (const auto& [number, timestamp] : numbers_) {
        result.emplace_back(number, timePointToUnix(timestamp));
    }
    
    return result;
}

void NumberStore::clear() {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    numbers_.clear();
}

size_t NumberStore::size() const {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    return numbers_.size();
}

bool NumberStore::empty() const {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    return numbers_.empty();
}

std::string NumberStore::getStatistics() const {
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    std::ostringstream oss;
    oss << "NumberStore Statistics:\n";
    oss << "  Total numbers: " << numbers_.size() << "\n";
    
    if (!numbers_.empty()) {
        oss << "  Range: " << numbers_.begin()->first 
            << " to " << numbers_.rbegin()->first << "\n";
            
        // Find oldest and newest timestamps
        auto oldest = std::min_element(numbers_.begin(), numbers_.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });
        auto newest = std::max_element(numbers_.begin(), numbers_.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });
            
        oss << "  Oldest entry: " << oldest->first 
            << " (timestamp: " << timePointToUnix(oldest->second) << ")\n";
        oss << "  Newest entry: " << newest->first 
            << " (timestamp: " << timePointToUnix(newest->second) << ")\n";
    }
    
    return oss.str();
}

uint64_t NumberStore::timePointToUnix(const std::chrono::system_clock::time_point& tp) const {
    return std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
}

} // namespace Threads
