/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * banker.h - Core system management
 *
 * Defines the BankerSystem class which manages all resource allocation matrices
 * and maintains system state with thread-safe operations.
 */

#pragma once

#include "types.h"
#include <pthread.h>
#include <memory>
#include <optional>

/**
 * @class BankerSystem
 * @brief Core banker's algorithm simulator maintaining resource allocation state
 * 
 * Thread-safe management of:
 * - Allocation matrix: Current resource allocation per process
 * - Maximum matrix: Maximum demand per process
 * - Need matrix: Computed as (Maximum - Allocation)
 * - Available vector: Currently available resources
 * 
 * All state modifications must acquire the state_mutex to ensure consistency.
 */
class BankerSystem {
public:
    /**
     * @brief Initialize the Banker System
     * @param num_processes Number of processes in the system
     * @param num_resources Number of resource types
     * @throws std::invalid_argument if parameters are invalid
     */
    BankerSystem(int num_processes, int num_resources);

    /**
     * @brief Destructor - cleans up pthread resources
     */
    ~BankerSystem();

    // Prevent copy operations (thread safety)
    BankerSystem(const BankerSystem&) = delete;
    BankerSystem& operator=(const BankerSystem&) = delete;

    // ==================== Initialization ====================

    /**
     * @brief Initialize system with allocation and maximum matrices
     * @param allocation Initial allocation matrix
     * @param maximum Maximum demand matrix
     * @param available Available resources
     * @return true if initialization successful, false otherwise
     */
    bool initialize(const ResourceMatrix& allocation,
                    const ResourceMatrix& maximum,
                    const ResourceVector& available);

    /**
     * @brief Validate the current system state for logical consistency
     * @return true if all matrices are valid, false otherwise
     */
    bool validateState() const;

    // ==================== Read Operations ====================

    /**
     * @brief Get snapshot of current allocation matrix (thread-safe)
     * @return Copy of allocation matrix
     */
    ResourceMatrix getAllocationMatrix() const;

    /**
     * @brief Get snapshot of current maximum matrix (thread-safe)
     * @return Copy of maximum matrix
     */
    ResourceMatrix getMaximumMatrix() const;

    /**
     * @brief Get snapshot of current need matrix (thread-safe)
     * @return Copy of need matrix
     */
    ResourceMatrix getNeedMatrix() const;

    /**
     * @brief Get snapshot of available resources (thread-safe)
     * @return Copy of available vector
     */
    ResourceVector getAvailableVector() const;

    /**
     * @brief Get current system state snapshot
     * @return SystemState containing all matrices and safety info
     */
    SystemState getSystemState() const;

    /**
     * @brief Get need for specific process
     * @param process_id Process ID
     * @return Need vector for the process
     */
    std::optional<ResourceVector> getNeedForProcess(ProcessId process_id) const;

    /**
     * @brief Get allocation for specific process
     * @param process_id Process ID
     * @return Allocation vector for the process
     */
    std::optional<ResourceVector> getAllocationForProcess(ProcessId process_id) const;

    // ==================== State Modification ====================

    /**
     * @brief Attempt to allocate resources to a process
     * 
     * Note: This operation requires external safety validation.
     * Use RequestHandler::canAllocate() for safe allocation.
     * 
     * @param process_id Process ID requesting resources
     * @param request Request vector
     * @return true if allocation successful, false otherwise
     */
    bool allocateResources(ProcessId process_id, const ResourceVector& request);

    /**
     * @brief Deallocate resources from a process (process completion)
     * @param process_id Process ID
     * @return true if deallocation successful, false otherwise
     */
    bool deallocateResources(ProcessId process_id);

    /**
     * @brief Rollback an allocation (used for failed tentative allocations)
     * @param process_id Process ID
     * @param request Request vector to rollback
     * @return true if rollback successful, false otherwise
     */
    bool rollbackAllocation(ProcessId process_id, const ResourceVector& request);

    // ==================== Query Methods ====================

    /**
     * @brief Get number of processes
     * @return Number of processes
     */
    int getNumProcesses() const { return num_processes_; }

    /**
     * @brief Get number of resource types
     * @return Number of resource types
     */
    int getNumResources() const { return num_resources_; }

    /**
     * @brief Check if a resource vector is valid (all non-negative)
     * @param vector Vector to validate
     * @return true if valid, false otherwise
     */
    static bool isValidVector(const ResourceVector& vector);

    /**
     * @brief Check if a matrix has valid dimensions
     * @param matrix Matrix to validate
     * @param expected_rows Expected number of rows
     * @param expected_cols Expected number of columns
     * @return true if valid, false otherwise
     */
    static bool isValidMatrix(const ResourceMatrix& matrix,
                             int expected_rows, int expected_cols);

    // ==================== Thread Safety ====================

    /**
     * @brief Acquire system state lock
     * Called automatically in thread-safe methods, exposed for advanced usage.
     */
    void lockState() const;

    /**
     * @brief Release system state lock
     * Called automatically in thread-safe methods, exposed for advanced usage.
     */
    void unlockState() const;

    /**
     * @brief RAII helper for automatic lock/unlock
     */
    class ScopedLock {
    public:
        explicit ScopedLock(const BankerSystem* system) : system_(system) {
            system_->lockState();
        }
        ~ScopedLock() {
            system_->unlockState();
        }
    private:
        const BankerSystem* system_;
    };

private:
    // System parameters
    int num_processes_;
    int num_resources_;

    // Resource allocation matrices
    ResourceMatrix allocation_;  // Allocation[i][j] = allocation of resource j to process i
    ResourceMatrix maximum_;     // Maximum[i][j] = maximum need of resource j by process i
    ResourceMatrix need_;        // Need[i][j] = Maximum[i][j] - Allocation[i][j]
    ResourceVector available_;   // Available[j] = currently available instances of resource j

    // Thread synchronization
    mutable pthread_mutex_t state_mutex_;

    // Helper methods
    void computeNeedMatrix();
};

// Unique pointer alias for convenience
using BankerSystemPtr = std::unique_ptr<BankerSystem>;
