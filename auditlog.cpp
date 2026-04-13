#include "auditlog.h"
#include <thread>
#include <chrono>
#include <stdexcept>
#include <random>

void AuditLogger::log_eviction(const std::string& key) {
    // Simulate the 50ms database latency
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    // Simulate the 1% chance of a network timeout throwing an exception
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(1, 100);
    
    if (distribution(generator) == 1) {
        throw std::runtime_error("Network Timeout during audit logging");
    }
}
