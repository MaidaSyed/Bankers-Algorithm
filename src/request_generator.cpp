/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * request_generator.cpp - Random request generation
 */

#include "request_generator.h"
#include <random>
#include <sstream>
#include <optional>
#include <chrono>

RequestGenerator::RequestGenerator(int num_processes, int num_resources,
                                   unsigned int seed)
    : num_processes_(num_processes), num_resources_(num_resources) {
    if (seed == 0) {
        seed = std::chrono::system_clock::now().time_since_epoch().count();
    }
    rng_.seed(seed);
}

ResourceRequest RequestGenerator::generateRandomRequest(int max_per_resource) {
    std::uniform_int_distribution<int> process_dist(0, num_processes_ - 1);
    std::uniform_int_distribution<int> resource_dist(0, max_per_resource);

    ResourceRequest req;
    req.process_id = process_dist(rng_);
    req.timestamp = std::chrono::system_clock::now();

    for (int i = 0; i < num_resources_; ++i) {
        req.request_vector.push_back(resource_dist(rng_));
    }

    req.request_id = generateRequestId();
    return req;
}

std::vector<ResourceRequest> RequestGenerator::generateBatch(int count,
                                                             int max_per_resource) {
    std::vector<ResourceRequest> batch;
    for (int i = 0; i < count; ++i) {
        batch.push_back(generateRandomRequest(max_per_resource));
    }
    return batch;
}

std::vector<ResourceRequest> RequestGenerator::generateLoadPattern(LoadPattern pattern) {
    std::vector<ResourceRequest> requests;

    switch (pattern) {
        case LoadPattern::LIGHT:
            requests = generateBatch(5, 1);
            break;

        case LoadPattern::MEDIUM:
            requests = generateBatch(15, 2);
            break;

        case LoadPattern::HEAVY:
            requests = generateBatch(50, 3);
            break;

        case LoadPattern::STRESS:
            requests = generateBatch(100, 5);
            break;
    }

    return requests;
}

void RequestGenerator::queueRequest(const ResourceRequest& request) {
    request_queue_.push(request);
}

std::optional<ResourceRequest> RequestGenerator::getNextQueued() {
    if (request_queue_.empty()) {
        return std::nullopt;
    }
    ResourceRequest req = request_queue_.front();
    request_queue_.pop();
    return req;
}

std::string RequestGenerator::generateRequestId() {
    static int counter = 0;
    std::stringstream ss;
    ss << "REQ_" << ++counter;
    return ss.str();
}
