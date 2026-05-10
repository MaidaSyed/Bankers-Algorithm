/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * banker.cpp - Core system implementation
 */

#include "banker.h"
#include "utils.h"
#include "logger.h"
#include <algorithm>
#include <sstream>
#include <cstring>

BankerSystem::BankerSystem(int num_processes, int num_resources)
    : num_processes_(num_processes), num_resources_(num_resources) {
    
    if (num_processes <= 0 || num_resources <= 0) {
        throw std::invalid_argument("Number of processes and resources must be positive");
    }

    // Initialize matrices with zeros
    allocation_ = ResourceMatrix(num_processes, ResourceVector(num_resources, 0));
    maximum_ = ResourceMatrix(num_processes, ResourceVector(num_resources, 0));
    need_ = ResourceMatrix(num_processes, ResourceVector(num_resources, 0));
    available_ = ResourceVector(num_resources, 0);

    // Initialize mutex
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&state_mutex_, &attr);
    pthread_mutexattr_destroy(&attr);

    logger().debug("BankerSystem", 
        "Initialized with " + std::to_string(num_processes) + 
        " processes, " + std::to_string(num_resources) + " resources");
}

BankerSystem::~BankerSystem() {
    pthread_mutex_destroy(&state_mutex_);
}

bool BankerSystem::initialize(const ResourceMatrix& allocation,
                              const ResourceMatrix& maximum,
                              const ResourceVector& available) {
    ScopedLock lock(this);

    // Validation
    if (!isValidMatrix(allocation, num_processes_, num_resources_)) {
        logger().error("BankerSystem", "Invalid allocation matrix dimensions");
        return false;
    }
    if (!isValidMatrix(maximum, num_processes_, num_resources_)) {
        logger().error("BankerSystem", "Invalid maximum matrix dimensions");
        return false;
    }
    if (available.size() != static_cast<size_t>(num_resources_)) {
        logger().error("BankerSystem", "Invalid available vector size");
        return false;
    }

    // Check that all values are non-negative
    if (!utils::isNonNegativeMatrix(allocation) ||
        !utils::isNonNegativeMatrix(maximum) ||
        !utils::isNonNegativeVector(available)) {
        logger().error("BankerSystem", "Matrices contain negative values");
        return false;
    }

    // Check that Allocation <= Maximum for all cells
    for (int i = 0; i < num_processes_; ++i) {
        for (int j = 0; j < num_resources_; ++j) {
            if (allocation[i][j] > maximum[i][j]) {
                logger().error("BankerSystem",
                    "Allocation[" + std::to_string(i) + "][" + std::to_string(j) +
                    "] > Maximum: " + std::to_string(allocation[i][j]) +
                    " > " + std::to_string(maximum[i][j]));
                return false;
            }
        }
    }

    // Set the matrices
    allocation_ = allocation;
    maximum_ = maximum;
    available_ = available;
    computeNeedMatrix();

    logger().info("BankerSystem", "System initialized successfully");
    return validateState();
}

bool BankerSystem::validateState() const {
    ScopedLock lock(this);

    // Check all matrices have correct dimensions
    if (allocation_.size() != static_cast<size_t>(num_processes_) ||
        maximum_.size() != static_cast<size_t>(num_processes_) ||
        need_.size() != static_cast<size_t>(num_processes_)) {
        return false;
    }

    for (int i = 0; i < num_processes_; ++i) {
        if (allocation_[i].size() != static_cast<size_t>(num_resources_) ||
            maximum_[i].size() != static_cast<size_t>(num_resources_) ||
            need_[i].size() != static_cast<size_t>(num_resources_)) {
            return false;
        }
    }

    if (available_.size() != static_cast<size_t>(num_resources_)) {
        return false;
    }

    // Check Need = Maximum - Allocation
    for (int i = 0; i < num_processes_; ++i) {
        for (int j = 0; j < num_resources_; ++j) {
            if (need_[i][j] != maximum_[i][j] - allocation_[i][j]) {
                return false;
            }
        }
    }

    // Check all values are non-negative
    if (!utils::isNonNegativeMatrix(allocation_) ||
        !utils::isNonNegativeMatrix(maximum_) ||
        !utils::isNonNegativeMatrix(need_) ||
        !utils::isNonNegativeVector(available_)) {
        return false;
    }

    return true;
}

ResourceMatrix BankerSystem::getAllocationMatrix() const {
    ScopedLock lock(this);
    return utils::matrixCopy(allocation_);
}

ResourceMatrix BankerSystem::getMaximumMatrix() const {
    ScopedLock lock(this);
    return utils::matrixCopy(maximum_);
}

ResourceMatrix BankerSystem::getNeedMatrix() const {
    ScopedLock lock(this);
    return utils::matrixCopy(need_);
}

ResourceVector BankerSystem::getAvailableVector() const {
    ScopedLock lock(this);
    return utils::vectorCopy(available_);
}

SystemState BankerSystem::getSystemState() const {
    ScopedLock lock(this);
    
    SystemState state;
    state.allocation = utils::matrixCopy(allocation_);
    state.maximum = utils::matrixCopy(maximum_);
    state.need = utils::matrixCopy(need_);
    state.available = utils::vectorCopy(available_);
    state.timestamp = std::chrono::system_clock::now();

    // Generate state ID
    std::stringstream ss;
    ss << "state_" << std::chrono::system_clock::now().time_since_epoch().count();
    state.state_id = ss.str();

    return state;
}

std::optional<ResourceVector> BankerSystem::getNeedForProcess(ProcessId process_id) const {
    ScopedLock lock(this);

    if (process_id < 0 || process_id >= num_processes_) {
        return std::nullopt;
    }
    return utils::vectorCopy(need_[process_id]);
}

std::optional<ResourceVector> BankerSystem::getAllocationForProcess(ProcessId process_id) const {
    ScopedLock lock(this);

    if (process_id < 0 || process_id >= num_processes_) {
        return std::nullopt;
    }
    return utils::vectorCopy(allocation_[process_id]);
}

bool BankerSystem::allocateResources(ProcessId process_id, const ResourceVector& request) {
    ScopedLock lock(this);

    // Validate process ID
    if (process_id < 0 || process_id >= num_processes_) {
        logger().warning("BankerSystem", "Invalid process ID: " + std::to_string(process_id));
        return false;
    }

    // Validate request vector size
    if (request.size() != static_cast<size_t>(num_resources_)) {
        logger().warning("BankerSystem", "Request vector size mismatch");
        return false;
    }

    // Check request <= Available
    if (!utils::vectorLessOrEqual(request, available_)) {
        logger().warning("BankerSystem", 
            "Request " + utils::formatVector(request) + " exceeds available " +
            utils::formatVector(available_));
        return false;
    }

    // Perform allocation
    for (int j = 0; j < num_resources_; ++j) {
        allocation_[process_id][j] += request[j];
        available_[j] -= request[j];
        need_[process_id][j] -= request[j];
    }

    logger().debug("BankerSystem",
        "Allocated " + utils::formatVector(request) + " to process " +
        std::to_string(process_id));

    return true;
}

bool BankerSystem::deallocateResources(ProcessId process_id) {
    ScopedLock lock(this);

    if (process_id < 0 || process_id >= num_processes_) {
        logger().warning("BankerSystem", "Invalid process ID: " + std::to_string(process_id));
        return false;
    }

    // Release all resources held by process
    ResourceVector released(num_resources_, 0);
    for (int j = 0; j < num_resources_; ++j) {
        released[j] = allocation_[process_id][j];
        available_[j] += allocation_[process_id][j];
        allocation_[process_id][j] = 0;
        need_[process_id][j] = maximum_[process_id][j];
    }

    logger().info("BankerSystem",
        "Process " + std::to_string(process_id) + " deallocated, released " +
        utils::formatVector(released));

    return true;
}

bool BankerSystem::rollbackAllocation(ProcessId process_id, const ResourceVector& request) {
    ScopedLock lock(this);

    if (process_id < 0 || process_id >= num_processes_) {
        logger().warning("BankerSystem", "Invalid process ID for rollback");
        return false;
    }

    if (request.size() != static_cast<size_t>(num_resources_)) {
        logger().warning("BankerSystem", "Request vector size mismatch for rollback");
        return false;
    }

    // Reverse the allocation
    for (int j = 0; j < num_resources_; ++j) {
        allocation_[process_id][j] -= request[j];
        available_[j] += request[j];
        need_[process_id][j] += request[j];
    }

    logger().debug("BankerSystem", 
        "Rolled back allocation of " + utils::formatVector(request) +
        " from process " + std::to_string(process_id));

    return true;
}

bool BankerSystem::isValidVector(const ResourceVector& vector) {
    return !vector.empty() && utils::isNonNegativeVector(vector);
}

bool BankerSystem::isValidMatrix(const ResourceMatrix& matrix, int expected_rows, int expected_cols) {
    if (static_cast<int>(matrix.size()) != expected_rows) {
        return false;
    }
    for (const auto& row : matrix) {
        if (static_cast<int>(row.size()) != expected_cols) {
            return false;
        }
    }
    return true;
}

void BankerSystem::lockState() const {
    pthread_mutex_lock(&state_mutex_);
}

void BankerSystem::unlockState() const {
    pthread_mutex_unlock(&state_mutex_);
}

void BankerSystem::computeNeedMatrix() {
    // Need = Maximum - Allocation
    for (int i = 0; i < num_processes_; ++i) {
        for (int j = 0; j < num_resources_; ++j) {
            need_[i][j] = maximum_[i][j] - allocation_[i][j];
        }
    }
}
