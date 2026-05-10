/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * input_handler.h - User input for matrices
 *
 * Provides functions to accept user input for:
 * - Number of processes and resources
 * - Allocation matrix
 * - Maximum matrix
 * - Available resources
 * Need matrix is auto-calculated as (Maximum - Allocation)
 */

#pragma once

#include "types.h"
#include "banker.h"
#include <string>
#include <optional>

/**
 * @class InputHandler
 * @brief Handles user input for system matrices
 */
class InputHandler {
public:
    /**
     * @brief Interactive input for processes and resources count
     * @param num_processes Output: number of processes
     * @param num_resources Output: number of resources
     * @return true if input valid, false otherwise
     */
    static bool inputDimensions(int& num_processes, int& num_resources);

    /**
     * @brief Interactive input for allocation matrix
     * @param num_processes Number of processes
     * @param num_resources Number of resources
     * @return Allocation matrix or empty if invalid
     */
    static std::optional<ResourceMatrix> inputAllocationMatrix(
        int num_processes, int num_resources);

    /**
     * @brief Interactive input for maximum matrix
     * @param num_processes Number of processes
     * @param num_resources Number of resources
     * @return Maximum matrix or empty if invalid
     */
    static std::optional<ResourceMatrix> inputMaximumMatrix(
        int num_processes, int num_resources);

    /**
     * @brief Interactive input for available resources
     * @param num_resources Number of resources
     * @return Available vector or empty if invalid
     */
    static std::optional<ResourceVector> inputAvailableVector(
        int num_resources);

    /**
     * @brief Full interactive setup flow
     * @param system BankerSystem to initialize
     * @return true if successful, false otherwise
     */
    static bool setupSystemFromUserInput(BankerSystem& system);

    /**
     * @brief Load preset matrices for quick demo (optional)
     * @param choice User's demo choice (1-5)
     * @param num_processes Output: number of processes
     * @param num_resources Output: number of resources
     * @param allocation Output: allocation matrix
     * @param maximum Output: maximum matrix
     * @param available Output: available resources
     * @return true if valid choice, false otherwise
     */
    static bool loadPresetExample(int choice,
        int& num_processes, int& num_resources,
        ResourceMatrix& allocation, ResourceMatrix& maximum,
        ResourceVector& available);
};
