/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * types.h - Common type definitions and data structures
 * 
 * Defines shared types used across the system for type safety and clarity.
 */

#pragma once

#include <vector>
#include <string>
#include <chrono>
#include <cstdint>

// Type aliases for clarity
using ResourceVector = std::vector<int>;
using ResourceMatrix = std::vector<std::vector<int>>;
using ProcessId = int;
using ResourceType = int;

// Represents a resource request/result
struct ResourceRequest {
    ProcessId process_id;
    ResourceVector request_vector;
    std::chrono::system_clock::time_point timestamp;
    std::string request_id;  // Unique identifier for tracking
};

// Result of a request processing
enum class AllocationDecision {
    GRANTED,
    DENIED_INSUFFICIENT_AVAILABLE,
    DENIED_WOULD_EXCEED_NEED,
    DENIED_UNSAFE_STATE,
    ERROR
};

struct AllocationResult {
    ProcessId process_id;
    ResourceVector request_vector;
    AllocationDecision decision;
    std::vector<ProcessId> safe_sequence;
    std::string reason;
    int64_t computation_time_us;  // Microseconds for safety check
    std::chrono::system_clock::time_point timestamp;
};

// System state snapshot
struct SystemState {
    ResourceMatrix allocation;
    ResourceMatrix maximum;
    ResourceMatrix need;
    ResourceVector available;
    bool is_safe;
    std::vector<ProcessId> safe_sequence;
    std::string state_id;
    std::chrono::system_clock::time_point timestamp;
};

// Logging levels
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    CRITICAL = 4
};

// Convert LogLevel to string
inline std::string logLevelToString(LogLevel level) {
    switch(level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

// Configuration for the simulator
struct SimulatorConfig {
    int num_processes;
    int num_resources;
    bool enable_gui;
    bool enable_file_logging;
    bool enable_syslog;
    bool enable_random_requests;
    std::string log_directory;
    int random_request_interval_ms;
};
