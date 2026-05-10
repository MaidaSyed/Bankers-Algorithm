/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * request_handler.h - Resource request validation and processing
 *
 * Handles resource requests by validating them and using the safety
 * algorithm to make safe allocation decisions.
 */

#pragma once

#include "types.h"
#include "banker.h"
#include <memory>

/**
 * @class RequestHandler
 * @brief Processes and validates resource allocation requests
 *
 * Request validation flow:
 * 1. Validate request <= Need[i]
 * 2. Validate request <= Available
 * 3. Tentatively allocate resources
 * 4. Run safety algorithm
 * 5. If safe: commit allocation, else: rollback
 * 6. Generate detailed result
 */
class RequestHandler {
public:
    /**
     * @brief Constructor
     * @param system Reference to the banker system
     */
    explicit RequestHandler(BankerSystem& system);

    /**
     * @brief Process a resource request
     * 
     * Validates and attempts to fulfill a resource request using the
     * banker's algorithm safety check.
     * 
     * @param process_id The process requesting resources
     * @param request The requested resource vector
     * @return AllocationResult with decision, reason, and safe sequence
     */
    AllocationResult processRequest(ProcessId process_id,
                                   const ResourceVector& request);

    /**
     * @brief Process a request without immediate decision (dry-run)
     * 
     * Simulates the request to determine if it would be safe without
     * modifying the actual system state.
     * 
     * @param process_id The process requesting resources
     * @param request The requested resource vector
     * @return AllocationResult with hypothetical decision
     */
    AllocationResult simulateRequest(ProcessId process_id,
                                    const ResourceVector& request);

    /**
     * @brief Handle process completion and resource release
     * 
     * When a process completes, it releases all held resources back
     * to the available pool.
     * 
     * @param process_id The process that completed
     * @return true if deallocation successful, false otherwise
     */
    bool handleProcessCompletion(ProcessId process_id);

    /**
     * @brief Get the current system state
     * @return Current SystemState snapshot
     */
    SystemState getSystemState() const;

    /**
     * @brief Clear request history (optional cleanup)
     */
    void clearHistory();

    /**
     * @brief Get count of processed requests
     * @return Number of requests processed
     */
    size_t getRequestCount() const { return request_history_.size(); }

    /**
     * @brief Get processing result at index
     * @param index Index into history
     * @return AllocationResult or nullptr if invalid
     */
    std::shared_ptr<AllocationResult> getRequestResult(size_t index) const;

private:
    BankerSystem& system_;
    std::vector<std::shared_ptr<AllocationResult>> request_history_;

    // Helper validation methods
    bool isValidProcessId(ProcessId process_id) const;
    bool isValidRequest(ProcessId process_id, const ResourceVector& request) const;
    bool exceedsNeed(ProcessId process_id, const ResourceVector& request) const;
    bool exceedsAvailable(const ResourceVector& request) const;
    std::string generateDenialReason(ProcessId process_id,
                                    const ResourceVector& request,
                                    AllocationDecision decision) const;
};

// Unique pointer alias
using RequestHandlerPtr = std::unique_ptr<RequestHandler>;
