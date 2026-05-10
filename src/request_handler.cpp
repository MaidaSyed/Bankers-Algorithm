/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * request_handler.cpp - Request processing implementation
 */

#include "request_handler.h"
#include "safety_algorithm.h"
#include "utils.h"
#include "logger.h"
#include <chrono>
#include <sstream>
#include <algorithm>

RequestHandler::RequestHandler(BankerSystem& system)
    : system_(system) {
    logger().info("RequestHandler", "Initialized");
}

AllocationResult RequestHandler::processRequest(ProcessId process_id,
                                                const ResourceVector& request) {
    AllocationResult result;
    result.process_id = process_id;
    result.request_vector = request;
    result.timestamp = std::chrono::system_clock::now();
    
    auto start_time = std::chrono::high_resolution_clock::now();

    // Validate process ID
    if (!isValidProcessId(process_id)) {
        result.decision = AllocationDecision::ERROR;
        result.reason = "Invalid process ID: " + std::to_string(process_id);
        logger().warning("RequestHandler", result.reason);
        return result;
    }

    // Validate request vector
    if (!isValidRequest(process_id, request)) {
        result.decision = AllocationDecision::ERROR;
        result.reason = "Invalid request vector size or format";
        logger().warning("RequestHandler", result.reason);
        return result;
    }

    // Check request <= Need[process_id]
    if (exceedsNeed(process_id, request)) {
        result.decision = AllocationDecision::DENIED_WOULD_EXCEED_NEED;
        result.reason = "Request exceeds need for process P" + std::to_string(process_id);
        logger().info("RequestHandler", "Request denied (exceeds need) for P" + 
                      std::to_string(process_id));
        auto end_time = std::chrono::high_resolution_clock::now();
        result.computation_time_us = 
            std::chrono::duration_cast<std::chrono::microseconds>(
                end_time - start_time).count();
        request_history_.push_back(std::make_shared<AllocationResult>(result));
        return result;
    }

    // Check request <= Available
    if (exceedsAvailable(request)) {
        result.decision = AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE;
        result.reason = "Insufficient available resources";
        logger().info("RequestHandler", "Request denied (insufficient available) for P" +
                      std::to_string(process_id));
        auto end_time = std::chrono::high_resolution_clock::now();
        result.computation_time_us =
            std::chrono::duration_cast<std::chrono::microseconds>(
                end_time - start_time).count();
        request_history_.push_back(std::make_shared<AllocationResult>(result));
        return result;
    }

    // Tentatively allocate
    if (!system_.allocateResources(process_id, request)) {
        result.decision = AllocationDecision::ERROR;
        result.reason = "Failed to allocate resources";
        logger().error("RequestHandler", result.reason);
        auto end_time = std::chrono::high_resolution_clock::now();
        result.computation_time_us =
            std::chrono::duration_cast<std::chrono::microseconds>(
                end_time - start_time).count();
        return result;
    }

    // Check if system remains safe
    if (SafetyAlgorithm::isSafe(system_, result.safe_sequence)) {
        result.decision = AllocationDecision::GRANTED;
        result.reason = "Request granted - system remains safe";
        logger().info("RequestHandler", 
            "Request GRANTED for P" + std::to_string(process_id) +
            " with safe sequence: " + utils::formatSequence(result.safe_sequence));

        // If process need becomes zero, consider it completed and release resources.
        auto remaining_need = system_.getNeedForProcess(process_id);
        if (remaining_need.has_value() &&
            std::all_of(remaining_need->begin(), remaining_need->end(),
                        [](int v) { return v == 0; })) {
            if (handleProcessCompletion(process_id)) {
                result.reason += " | Process completed and resources released";
                // Recompute safe sequence after resource release.
                SafetyAlgorithm::isSafe(system_, result.safe_sequence);
                logger().info("RequestHandler",
                    "Process P" + std::to_string(process_id) +
                    " completed after grant; resources released to available pool");
            } else {
                logger().warning("RequestHandler",
                    "Process P" + std::to_string(process_id) +
                    " reached zero need but resource release failed");
            }
        }
    } else {
        // Rollback if unsafe
        system_.rollbackAllocation(process_id, request);
        result.decision = AllocationDecision::DENIED_UNSAFE_STATE;
        result.reason = "Request would lead to unsafe state";
        logger().info("RequestHandler",
            "Request DENIED for P" + std::to_string(process_id) +
            " - would result in unsafe state");
    }

    result.computation_time_us = SafetyAlgorithm::getLastComputationTime();

    auto end_time = std::chrono::high_resolution_clock::now();
    result.computation_time_us +=
        std::chrono::duration_cast<std::chrono::microseconds>(
            end_time - start_time).count();

    // Store in history
    request_history_.push_back(std::make_shared<AllocationResult>(result));

    return result;
}

AllocationResult RequestHandler::simulateRequest(ProcessId process_id,
                                                 const ResourceVector& request) {
    AllocationResult result;
    result.process_id = process_id;
    result.request_vector = request;
    result.timestamp = std::chrono::system_clock::now();

    auto start_time = std::chrono::high_resolution_clock::now();

    // Validate process ID
    if (!isValidProcessId(process_id)) {
        result.decision = AllocationDecision::ERROR;
        result.reason = "Invalid process ID";
        return result;
    }

    // Validate request
    if (!isValidRequest(process_id, request)) {
        result.decision = AllocationDecision::ERROR;
        result.reason = "Invalid request vector";
        return result;
    }

    // Check constraints without modifying state
    if (exceedsNeed(process_id, request)) {
        result.decision = AllocationDecision::DENIED_WOULD_EXCEED_NEED;
        result.reason = "Request exceeds need";
        return result;
    }

    if (exceedsAvailable(request)) {
        result.decision = AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE;
        result.reason = "Insufficient available resources";
        return result;
    }

    // Test safety without modifying state
    if (SafetyAlgorithm::wouldRemainSafe(system_, process_id, request,
                                         result.safe_sequence)) {
        result.decision = AllocationDecision::GRANTED;
        result.reason = "Request would be safe (simulation)";
    } else {
        result.decision = AllocationDecision::DENIED_UNSAFE_STATE;
        result.reason = "Request would result in unsafe state (simulation)";
    }

    result.computation_time_us = SafetyAlgorithm::getLastComputationTime();

    auto end_time = std::chrono::high_resolution_clock::now();
    result.computation_time_us +=
        std::chrono::duration_cast<std::chrono::microseconds>(
            end_time - start_time).count();

    return result;
}

bool RequestHandler::handleProcessCompletion(ProcessId process_id) {
    logger().info("RequestHandler", "Process P" + std::to_string(process_id) + " completing");
    return system_.deallocateResources(process_id);
}

SystemState RequestHandler::getSystemState() const {
    return system_.getSystemState();
}

void RequestHandler::clearHistory() {
    request_history_.clear();
}

std::shared_ptr<AllocationResult> RequestHandler::getRequestResult(size_t index) const {
    if (index >= request_history_.size()) {
        return nullptr;
    }
    return request_history_[index];
}

bool RequestHandler::isValidProcessId(ProcessId process_id) const {
    return process_id >= 0 && process_id < system_.getNumProcesses();
}

bool RequestHandler::isValidRequest(ProcessId process_id,
                                    const ResourceVector& request) const {
    if (!isValidProcessId(process_id)) return false;
    if (request.size() != static_cast<size_t>(system_.getNumResources())) return false;
    return BankerSystem::isValidVector(request);
}

bool RequestHandler::exceedsNeed(ProcessId process_id,
                                 const ResourceVector& request) const {
    auto need = system_.getNeedForProcess(process_id);
    if (!need.has_value()) return true;
    return !utils::vectorLessOrEqual(request, need.value());
}

bool RequestHandler::exceedsAvailable(const ResourceVector& request) const {
    auto available = system_.getAvailableVector();
    return !utils::vectorLessOrEqual(request, available);
}

std::string RequestHandler::generateDenialReason(ProcessId process_id,
                                                const ResourceVector& request,
                                                AllocationDecision decision) const {
    std::stringstream ss;

    switch (decision) {
        case AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE:
            ss << "Process P" << process_id << " requested "
               << utils::formatVector(request)
               << " but only " << utils::formatVector(system_.getAvailableVector())
               << " is available";
            break;

        case AllocationDecision::DENIED_WOULD_EXCEED_NEED: {
            auto need = system_.getNeedForProcess(process_id);
            if (need.has_value()) {
                ss << "Process P" << process_id << " requested "
                   << utils::formatVector(request)
                   << " but maximum need is "
                   << utils::formatVector(need.value());
            }
            break;
        }

        case AllocationDecision::DENIED_UNSAFE_STATE:
            ss << "Satisfying request would put system in unsafe state";
            break;

        case AllocationDecision::ERROR:
            ss << "Error processing request";
            break;

        default:
            ss << "Unknown reason";
    }

    return ss.str();
}
