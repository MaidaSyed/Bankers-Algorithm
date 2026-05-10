/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * safety_algorithm.cpp - Safety checking implementation
 */

#include "safety_algorithm.h"
#include "utils.h"
#include "logger.h"
#include <chrono>
#include <algorithm>
#include <sstream>

// Static member initialization
int64_t SafetyAlgorithm::last_computation_time_us_ = 0;
std::string SafetyAlgorithm::last_debug_info_;

bool SafetyAlgorithm::isSafe(const BankerSystem& system,
                             std::vector<ProcessId>& safe_sequence) {
    auto start_time = std::chrono::high_resolution_clock::now();

    // Get current system state (thread-safe)
    ResourceMatrix allocation = system.getAllocationMatrix();
    ResourceMatrix maximum = system.getMaximumMatrix();
    ResourceVector available = system.getAvailableVector();

    bool result = checkSafety(allocation, maximum, available, safe_sequence);

    // Measure computation time
    auto end_time = std::chrono::high_resolution_clock::now();
    last_computation_time_us_ = std::chrono::duration_cast<std::chrono::microseconds>(
        end_time - start_time).count();

    std::stringstream debug_ss;
    debug_ss << "Safety check completed in " << last_computation_time_us_ << " μs. "
             << "Result: " << (result ? "SAFE" : "UNSAFE") << ". "
             << "Safe sequence: " << (result ? utils::formatSequence(safe_sequence) : "N/A");
    last_debug_info_ = debug_ss.str();

    logger().debug("SafetyAlgorithm", last_debug_info_);
    return result;
}

bool SafetyAlgorithm::wouldRemainSafe(const BankerSystem& system,
                                      ProcessId process_id,
                                      const ResourceVector& request,
                                      std::vector<ProcessId>& safe_sequence) {
    auto start_time = std::chrono::high_resolution_clock::now();

    // Get current state
    ResourceMatrix allocation = system.getAllocationMatrix();
    ResourceMatrix maximum = system.getMaximumMatrix();
    ResourceVector available = system.getAvailableVector();

    // Validate process ID
    if (process_id < 0 || process_id >= static_cast<int>(allocation.size())) {
        logger().warning("SafetyAlgorithm", "Invalid process ID: " + std::to_string(process_id));
        return false;
    }

    // Validate request vector
    if (request.size() != available.size()) {
        logger().warning("SafetyAlgorithm", "Request vector size mismatch");
        return false;
    }

    // Tentatively allocate resources
    ResourceVector available_copy = utils::vectorCopy(available);
    ResourceMatrix allocation_copy = utils::matrixCopy(allocation);

    // Additional check: request <= available
    if (!utils::vectorLessOrEqual(request, available_copy)) {
        logger().debug("SafetyAlgorithm", "Request exceeds available resources");
        return false;
    }

    // Additional check: request <= need
    ResourceVector need_i = utils::vectorSub(maximum[process_id], allocation[process_id]);
    if (!utils::vectorLessOrEqual(request, need_i)) {
        logger().debug("SafetyAlgorithm", "Request exceeds need");
        return false;
    }

    // Perform tentative allocation
    for (size_t j = 0; j < request.size(); ++j) {
        allocation_copy[process_id][j] += request[j];
        available_copy[j] -= request[j];
    }

    // Check safety with tentative state
    bool result = checkSafety(allocation_copy, maximum, available_copy, safe_sequence);

    // Measure computation time
    auto end_time = std::chrono::high_resolution_clock::now();
    last_computation_time_us_ = std::chrono::duration_cast<std::chrono::microseconds>(
        end_time - start_time).count();

    logger().debug("SafetyAlgorithm",
        "Tentative allocation check for P" + std::to_string(process_id) + ": " +
        (result ? "SAFE" : "UNSAFE"));

    return result;
}

bool SafetyAlgorithm::checkSafety(const ResourceMatrix& allocation,
                                  const ResourceMatrix& maximum,
                                  const ResourceVector& available,
                                  std::vector<ProcessId>& safe_sequence) {
    int n = allocation.size();      // Number of processes
    int m = available.size();        // Number of resources

    if (n == 0 || m == 0) {
        return true;
    }

    // Validate all matrices
    if (!utils::checkMatrixDimensions(allocation, n, m) ||
        !utils::checkMatrixDimensions(maximum, n, m)) {
        logger().error("SafetyAlgorithm", "Matrix dimension mismatch in safety check");
        return false;
    }

    // Initialize Work = Available, Finish[] = false
    ResourceVector work = utils::vectorCopy(available);
    std::vector<bool> finish(n, false);
    safe_sequence.clear();

    // Safety algorithm implementation
    for (int count = 0; count < n; ++count) {
        bool found = false;

        // Find a process i such that Finish[i] == false and Need[i] <= Work
        for (int i = 0; i < n; ++i) {
            if (finish[i]) continue;

            // Compute Need[i] = Maximum[i] - Allocation[i]
            ResourceVector need_i;
            for (int j = 0; j < m; ++j) {
                need_i.push_back(maximum[i][j] - allocation[i][j]);
            }

            // Check if Need[i] <= Work
            if (utils::vectorLessOrEqual(need_i, work)) {
                // Found! Process i can complete
                found = true;

                // Work = Work + Allocation[i]
                for (int j = 0; j < m; ++j) {
                    work[j] += allocation[i][j];
                }

                // Finish[i] = true
                finish[i] = true;
                safe_sequence.push_back(i);

                break;
            }
        }

        // If no suitable process found, system is not safe
        if (!found) {
            safe_sequence.clear();
            return false;
        }
    }

    // All processes finished successfully - system is safe
    return true;
}
