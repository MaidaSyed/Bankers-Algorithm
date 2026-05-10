/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * logger.h - Cross-platform logging system
 *
 * Provides file-based and syslog logging with thread-safe operations.
 * On Windows: file logging only
 * On Linux: file logging + syslog to /var/log/syslog
 */

#pragma once

#include "types.h"
#include <string>
#include <fstream>
#include <pthread.h>
#include <memory>

/**
 * @class Logger
 * @brief Centralized logging system with file and syslog support
 *
 * Features:
 * - Thread-safe file I/O with mutex protection
 * - Multiple log levels (DEBUG, INFO, WARNING, ERROR, CRITICAL)
 * - Timestamped entries with microsecond precision
 * - Cross-platform (Windows: file only, Linux: file + syslog)
 * - Singleton pattern for global access
 */
class Logger {
public:
    /**
     * @brief Get the singleton logger instance
     * @return Reference to the logger
     */
    static Logger& getInstance();

    /**
     * @brief Initialize the logger
     * 
     * @param log_directory Directory for log files
     * @param enable_file_logging Enable file logging
     * @param enable_syslog Enable syslog (Linux only)
     * @param session_name Session identifier for log organization
     * @return true if initialization successful
     */
    bool initialize(const std::string& log_directory = "./logs",
                   bool enable_file_logging = true,
                   bool enable_syslog = true,
                   const std::string& session_name = "default");

    /**
     * @brief Log a message at specified level
     * @param level Log level
     * @param component Component name (e.g., "RequestHandler", "SafetyCheck")
     * @param message Message to log
     */
    void log(LogLevel level, const std::string& component, const std::string& message);

    /**
     * @brief Convenience method - log DEBUG level
     */
    void debug(const std::string& component, const std::string& message) {
        log(LogLevel::DEBUG, component, message);
    }

    /**
     * @brief Convenience method - log INFO level
     */
    void info(const std::string& component, const std::string& message) {
        log(LogLevel::INFO, component, message);
    }

    /**
     * @brief Convenience method - log WARNING level
     */
    void warning(const std::string& component, const std::string& message) {
        log(LogLevel::WARNING, component, message);
    }

    /**
     * @brief Convenience method - log ERROR level
     */
    void error(const std::string& component, const std::string& message) {
        log(LogLevel::ERROR, component, message);
    }

    /**
     * @brief Convenience method - log CRITICAL level
     */
    void critical(const std::string& component, const std::string& message) {
        log(LogLevel::CRITICAL, component, message);
    }

    /**
     * @brief Log an allocation request result
     * @param result The allocation result to log
     */
    void logAllocationResult(const AllocationResult& result);

    /**
     * @brief Log system state
     * @param state The system state to log
     */
    void logSystemState(const SystemState& state);

    /**
     * @brief Flush all pending logs
     */
    void flush();

    /**
     * @brief Shutdown the logger and close files
     */
    void shutdown();

    /**
     * @brief Get current log file path
     * @return Path to current session log file
     */
    std::string getLogFilePath() const { return log_file_path_; }

    /**
     * @brief Set minimum log level for file output
     * @param level Minimum level to log
     */
    void setFileLogLevel(LogLevel level) { file_log_level_ = level; }

    /**
     * @brief Set minimum log level for syslog output
     * @param level Minimum level to log
     */
    void setSyslogLogLevel(LogLevel level) { syslog_log_level_ = level; }

private:
    Logger() = default;
    ~Logger();

    // Prevent copy/move
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // File logging
    std::unique_ptr<std::ofstream> log_file_;
    std::string log_file_path_;
    LogLevel file_log_level_ = LogLevel::DEBUG;

    // Syslog logging
    bool syslog_enabled_ = false;
    LogLevel syslog_log_level_ = LogLevel::INFO;

    // Thread safety
    mutable pthread_mutex_t log_mutex_;
    bool mutex_initialized_ = false;

    // State
    bool initialized_ = false;

    // Helper methods
    std::string formatLogEntry(LogLevel level, const std::string& component,
                               const std::string& message) const;
    void logToFile(const std::string& entry);
    void logToSyslog(const std::string& entry, LogLevel level);
    int logLevelToSyslogPriority(LogLevel level) const;
};

// Convenience global logger accessor
inline Logger& logger() {
    return Logger::getInstance();
}

// RAII guard for automatic logger initialization
class LoggerGuard {
public:
    LoggerGuard(const std::string& log_dir = "./logs",
               bool enable_file = true,
               bool enable_syslog = true)
        : logger_(Logger::getInstance()) {
        logger_.initialize(log_dir, enable_file, enable_syslog);
    }

    ~LoggerGuard() {
        logger_.shutdown();
    }

private:
    Logger& logger_;
};
