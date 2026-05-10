/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * logger.cpp - Logging implementation
 */

#include "logger.h"
#include <iostream>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <filesystem>

#ifdef LINUX_BUILD
#include <syslog.h>
#endif

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

bool Logger::initialize(const std::string& log_directory,
                        bool enable_file_logging,
                        bool enable_syslog,
                        const std::string& session_name) {
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&log_mutex_, &attr);
    pthread_mutexattr_destroy(&attr);
    mutex_initialized_ = true;

    if (enable_file_logging) {
        try {
            // Create log directory if it doesn't exist
            std::filesystem::create_directories(log_directory);

            // Generate timestamped log file
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << std::put_time(std::localtime(&time_t), "%Y%m%d_%H%M%S");
            std::string timestamp = ss.str();

            log_file_path_ = log_directory + "/session_" + session_name +
                           "_" + timestamp + ".log";

            log_file_ = std::make_unique<std::ofstream>(log_file_path_,
                                                        std::ios::app);

            if (!log_file_->is_open()) {
                std::cerr << "Failed to open log file: " << log_file_path_ << std::endl;
                return false;
            }

            log(LogLevel::INFO, "Logger", "Log file initialized: " + log_file_path_);
        } catch (const std::exception& e) {
            std::cerr << "Logger initialization error: " << e.what() << std::endl;
            return false;
        }
    }

#ifdef LINUX_BUILD
    if (enable_syslog) {
        openlog("BankersSimulator", LOG_PID, LOG_USER);
        syslog_enabled_ = true;
        log(LogLevel::INFO, "Logger", "Syslog initialized");
    }
#endif

    initialized_ = true;
    return true;
}

void Logger::log(LogLevel level, const std::string& component,
                const std::string& message) {
    if (!mutex_initialized_) return;

    pthread_mutex_lock(&log_mutex_);

    std::string entry = formatLogEntry(level, component, message);

    if (log_file_ && static_cast<int>(level) >= static_cast<int>(file_log_level_)) {
        logToFile(entry);
    }

#ifdef LINUX_BUILD
    if (syslog_enabled_ && static_cast<int>(level) >= static_cast<int>(syslog_log_level_)) {
        logToSyslog(entry, level);
    }
#endif

    // Also print to console for important messages
    if (static_cast<int>(level) >= static_cast<int>(LogLevel::WARNING)) {
        std::cerr << entry << std::endl;
    }

    pthread_mutex_unlock(&log_mutex_);
}

void Logger::logAllocationResult(const AllocationResult& result) {
    std::stringstream ss;
    ss << "Process P" << result.process_id << " - Request: "
       << "[";
    for (size_t i = 0; i < result.request_vector.size(); ++i) {
        ss << result.request_vector[i];
        if (i < result.request_vector.size() - 1) ss << ", ";
    }
    ss << "] - Decision: ";

    switch (result.decision) {
        case AllocationDecision::GRANTED: ss << "GRANTED"; break;
        case AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE:
            ss << "DENIED (insufficient)"; break;
        case AllocationDecision::DENIED_WOULD_EXCEED_NEED:
            ss << "DENIED (exceeds need)"; break;
        case AllocationDecision::DENIED_UNSAFE_STATE:
            ss << "DENIED (unsafe)"; break;
        case AllocationDecision::ERROR: ss << "ERROR"; break;
    }

    ss << " - Time: " << result.computation_time_us << "μs";

    LogLevel level = (result.decision == AllocationDecision::GRANTED) ?
                    LogLevel::INFO : LogLevel::WARNING;
    log(level, "RequestResult", ss.str());
}

void Logger::logSystemState(const SystemState& state) {
    std::stringstream ss;
    ss << "System state " << state.state_id << " - Safe: "
       << (state.is_safe ? "YES" : "NO");
    log(LogLevel::DEBUG, "SystemState", ss.str());
}

void Logger::flush() {
    if (!mutex_initialized_) return;

    pthread_mutex_lock(&log_mutex_);
    if (log_file_ && log_file_->is_open()) {
        log_file_->flush();
    }
    pthread_mutex_unlock(&log_mutex_);
}

void Logger::shutdown() {
    if (!mutex_initialized_) return;

    pthread_mutex_lock(&log_mutex_);

    log(LogLevel::INFO, "Logger", "Shutting down...");

    if (log_file_ && log_file_->is_open()) {
        log_file_->close();
    }

#ifdef LINUX_BUILD
    if (syslog_enabled_) {
        closelog();
    }
#endif

    initialized_ = false;
    pthread_mutex_unlock(&log_mutex_);
    pthread_mutex_destroy(&log_mutex_);
}

Logger::~Logger() {
    if (initialized_) {
        shutdown();
    }
}

std::string Logger::formatLogEntry(LogLevel level, const std::string& component,
                                   const std::string& message) const {
    // Get current time with microsecond precision
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(
        now.time_since_epoch()) % 1000000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(6) << microseconds.count();
    ss << " [" << logLevelToString(level) << "] ";
    ss << std::setfill(' ') << std::setw(15) << component << " | ";
    ss << message;

    return ss.str();
}

void Logger::logToFile(const std::string& entry) {
    if (log_file_ && log_file_->is_open()) {
        *log_file_ << entry << std::endl;
    }
}

void Logger::logToSyslog(const std::string& entry, LogLevel level) {
#ifdef LINUX_BUILD
    ::syslog(logLevelToSyslogPriority(level), "%s", entry.c_str());
#endif
}

int Logger::logLevelToSyslogPriority(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG: return LOG_DEBUG;
        case LogLevel::INFO: return LOG_INFO;
        case LogLevel::WARNING: return LOG_WARNING;
        case LogLevel::ERROR: return LOG_ERR;
        case LogLevel::CRITICAL: return LOG_CRIT;
        default: return LOG_INFO;
    }
}
