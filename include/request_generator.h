/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * request_generator.h - Random request generation for testing
 *
 * Generates random resource requests for stress testing and demonstrations.
 */

#pragma once

#include "types.h"
#include <vector>
#include <random>
#include <queue>
#include <optional>

/**
 * @class RequestGenerator
 * @brief Generates random resource requests for testing
 *
 * Useful for:
 * - Stress testing the system with many requests
 * - Generating demo scenarios
 * - Performance profiling
 */
class RequestGenerator {
public:
    /**
     * @brief Constructor
     * @param num_processes Number of processes in system
     * @param num_resources Number of resource types
     * @param seed Random seed (0 for system time)
     */
    RequestGenerator(int num_processes, int num_resources, unsigned int seed = 0);

    /**
     * @brief Generate a single random request
     * 
     * Randomly selects a process and generates a request vector
     * with values between 0 and max_per_resource.
     * 
     * @param max_per_resource Maximum resources to request per type
     * @return ResourceRequest with random values
     */
    ResourceRequest generateRandomRequest(int max_per_resource = 3);

    /**
     * @brief Generate multiple requests
     * @param count Number of requests to generate
     * @param max_per_resource Maximum resources per type
     * @return Vector of random requests
     */
    std::vector<ResourceRequest> generateBatch(int count, int max_per_resource = 3);

    /**
     * @brief Generate a load pattern with specific characteristics
     * 
     * Useful for testing specific scenarios:
     * - LIGHT: Few requests, small resource amounts
     * - MEDIUM: Moderate requests and amounts
     * - HEAVY: Many large requests
     * - STRESS: Very large requests, near system limits
     * 
     * @param pattern Load pattern type
     * @return Vector of requests for that pattern
     */
    enum class LoadPattern { LIGHT, MEDIUM, HEAVY, STRESS };
    std::vector<ResourceRequest> generateLoadPattern(LoadPattern pattern);

    /**
     * @brief Queue request for sequential processing
     * @param request Request to queue
     */
    void queueRequest(const ResourceRequest& request);

    /**
     * @brief Get next queued request
     * @return Request, or empty if queue empty
     */
    std::optional<ResourceRequest> getNextQueued();

    /**
     * @brief Clear request queue
     */
    void clearQueue() { request_queue_ = std::queue<ResourceRequest>(); }

    /**
     * @brief Get queue size
     * @return Number of queued requests
     */
    size_t queueSize() const { return request_queue_.size(); }

private:
    int num_processes_;
    int num_resources_;
    std::mt19937 rng_;

    std::queue<ResourceRequest> request_queue_;

    std::string generateRequestId();
};
