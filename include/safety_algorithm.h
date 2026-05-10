/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * safety_algorithm.h - Safety checking and sequence generation
 *
 * Implements the core safety algorithm that determines if the system
 * can safely process remaining requests without entering deadlock.
 */

#pragma once

#include "types.h"
#include "banker.h"
#include <vector>
#include <cstdint>

/**
 * @class SafetyAlgorithm
 * @brief Implements the banker's algorithm safety check
 *
 * The safety algorithm:
 * 1. Initialize Work[] = Available, Finish[i] = false for all i
 * 2. Find process i such that:
 *    - Finish[i] == false
 *    - Need[i] <= Work
 *    If no such process exists, go to step 4
 * 3. Work = Work + Allocation[i], Finish[i] = true, go back to step 2
 * 4. If Finish[i] == true for all i, system is SAFE
 *
 * Time Complexity: O(n^2 * m) where n = processes, m = resource types
 */
class SafetyAlgorithm {
public:
    /**
     * @brief Check if the system is in a safe state
     * 
     * Performs the safety algorithm on the current system state.
     * If safe, computes and returns the safe sequence.
     * 
     * @param system The banker system to check
     * @param safe_sequence Output parameter: processes in safe execution order
     * @return true if system is safe, false otherwise
     */
    static bool isSafe(const BankerSystem& system,
                       std::vector<ProcessId>& safe_sequence);

    /**
     * @brief Check if system remains safe after tentative resource allocation
     * 
     * Simulates allocating resources and checks if system stays safe.
     * Does NOT modify the actual system state.
     * 
     * @param system The banker system
     * @param process_id Process requesting resources
     * @param request Request vector
     * @param safe_sequence Output: safe sequence if allocation is safe
     * @return true if allocation would keep system safe, false otherwise
     */
    static bool wouldRemainSafe(const BankerSystem& system,
                                ProcessId process_id,
                                const ResourceVector& request,
                                std::vector<ProcessId>& safe_sequence);

    /**
     * @brief Get the computation time of the last safety check
     * @return Time in microseconds
     */
    static int64_t getLastComputationTime() {
        return last_computation_time_us_;
    }

    /**
     * @brief Get detailed debugging information about safety check
     * @return Human-readable description of the last check
     */
    static std::string getLastDebugInfo() {
        return last_debug_info_;
    }

private:
    // Performance tracking
    static int64_t last_computation_time_us_;
    static std::string last_debug_info_;

    /**
     * @brief Internal implementation of safety check
     * 
     * @param allocation Current allocation matrix
     * @param maximum Current maximum matrix
     * @param available Current available vector
     * @param safe_sequence Output: safe sequence
     * @return true if safe
     */
    static bool checkSafety(const ResourceMatrix& allocation,
                           const ResourceMatrix& maximum,
                           const ResourceVector& available,
                           std::vector<ProcessId>& safe_sequence);
};
