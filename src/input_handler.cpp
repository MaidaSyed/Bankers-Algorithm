/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * input_handler.cpp - User input implementation
 */

#include "input_handler.h"
#include "logger.h"
#include "utils.h"
#include <iostream>
#include <sstream>
#include <algorithm>

bool InputHandler::inputDimensions(int& num_processes, int& num_resources) {
    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║        System Initialization - Enter Dimensions        ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    while (true) {
        std::cout << "Enter number of processes (1-20): ";
        if (!(std::cin >> num_processes) || num_processes < 1 || num_processes > 20) {
            std::cout << "  ✗ Invalid input. Enter a number between 1 and 20.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        break;
    }

    while (true) {
        std::cout << "Enter number of resources (1-10): ";
        if (!(std::cin >> num_resources) || num_resources < 1 || num_resources > 10) {
            std::cout << "  ✗ Invalid input. Enter a number between 1 and 10.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        break;
    }

    logger().info("InputHandler", 
        "Dimensions accepted: " + std::to_string(num_processes) + " processes, " +
        std::to_string(num_resources) + " resources");

    return true;
}

std::optional<ResourceMatrix> InputHandler::inputAllocationMatrix(
    int num_processes, int num_resources) {
    
    ResourceMatrix allocation;
    allocation.resize(num_processes, ResourceVector(num_resources));

    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║        Enter ALLOCATION Matrix                        ║\n";
    std::cout << "║        (Currently allocated resources per process)    ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    for (int i = 0; i < num_processes; ++i) {
        std::cout << "Process P" << i << " allocation [";
        for (int j = 0; j < num_resources; ++j) {
            std::cout << "R" << j;
            if (j < num_resources - 1) std::cout << ",";
        }
        std::cout << "]: ";

        for (int j = 0; j < num_resources; ++j) {
            if (!(std::cin >> allocation[i][j])) {
                std::cout << "  ✗ Invalid input.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                return std::nullopt;
            }
            if (allocation[i][j] < 0) {
                std::cout << "  ✗ Negative values not allowed.\n";
                return std::nullopt;
            }
        }
    }

    logger().info("InputHandler", "Allocation matrix accepted");
    return allocation;
}

std::optional<ResourceMatrix> InputHandler::inputMaximumMatrix(
    int num_processes, int num_resources) {
    
    ResourceMatrix maximum;
    maximum.resize(num_processes, ResourceVector(num_resources));

    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║           Enter MAXIMUM Matrix                        ║\n";
    std::cout << "║        (Max resources each process may request)       ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    for (int i = 0; i < num_processes; ++i) {
        std::cout << "Process P" << i << " maximum [";
        for (int j = 0; j < num_resources; ++j) {
            std::cout << "R" << j;
            if (j < num_resources - 1) std::cout << ",";
        }
        std::cout << "]: ";

        for (int j = 0; j < num_resources; ++j) {
            if (!(std::cin >> maximum[i][j])) {
                std::cout << "  ✗ Invalid input.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                return std::nullopt;
            }
            if (maximum[i][j] < 0) {
                std::cout << "  ✗ Negative values not allowed.\n";
                return std::nullopt;
            }
        }
    }

    logger().info("InputHandler", "Maximum matrix accepted");
    return maximum;
}

std::optional<ResourceVector> InputHandler::inputAvailableVector(
    int num_resources) {
    
    ResourceVector available(num_resources);

    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║        Enter AVAILABLE Resources Vector               ║\n";
    std::cout << "║     (Currently available resources in the system)     ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    std::cout << "Available resources [";
    for (int i = 0; i < num_resources; ++i) {
        std::cout << "R" << i;
        if (i < num_resources - 1) std::cout << ",";
    }
    std::cout << "]: ";

    for (int i = 0; i < num_resources; ++i) {
        if (!(std::cin >> available[i])) {
            std::cout << "  ✗ Invalid input.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return std::nullopt;
        }
        if (available[i] < 0) {
            std::cout << "  ✗ Negative values not allowed.\n";
            return std::nullopt;
        }
    }

    logger().info("InputHandler", "Available vector accepted");
    return available;
}

bool InputHandler::setupSystemFromUserInput(BankerSystem& system) {
    int num_processes, num_resources;

    // Get dimensions
    if (!inputDimensions(num_processes, num_resources)) {
        logger().error("InputHandler", "Failed to get dimensions");
        return false;
    }

    // Get allocation matrix
    auto allocation_opt = inputAllocationMatrix(num_processes, num_resources);
    if (!allocation_opt) {
        logger().error("InputHandler", "Failed to get allocation matrix");
        return false;
    }

    // Get maximum matrix
    auto maximum_opt = inputMaximumMatrix(num_processes, num_resources);
    if (!maximum_opt) {
        logger().error("InputHandler", "Failed to get maximum matrix");
        return false;
    }

    // Get available vector
    auto available_opt = inputAvailableVector(num_resources);
    if (!available_opt) {
        logger().error("InputHandler", "Failed to get available vector");
        return false;
    }

    // Initialize system
    bool success = system.initialize(*allocation_opt, *maximum_opt, *available_opt);
    if (!success) {
        std::cout << "\n✗ System initialization failed. Check your input.\n";
        logger().error("InputHandler", "System initialization failed");
        return false;
    }

    std::cout << "\n✓ System initialized successfully!\n\n";
    std::cout << utils::formatMatrix(*allocation_opt, "Allocation Matrix") << "\n";
    std::cout << utils::formatMatrix(*maximum_opt, "Maximum Matrix") << "\n";
    std::cout << utils::formatMatrix(system.getNeedMatrix(), "Need Matrix (Auto-calculated)") << "\n";
    std::cout << utils::formatVector(*available_opt, "Available Vector") << "\n\n";

    logger().info("InputHandler", "System setup complete");
    return true;
}

bool InputHandler::loadPresetExample(int choice,
    int& num_processes, int& num_resources,
    ResourceMatrix& allocation, ResourceMatrix& maximum,
    ResourceVector& available) {
    
    switch (choice) {
        case 1:  // Small example
            num_processes = 5;
            num_resources = 3;
            allocation = {
                {0, 1, 0},
                {2, 0, 0},
                {3, 0, 2},
                {2, 1, 1},
                {0, 0, 2}
            };
            maximum = {
                {7, 5, 3},
                {3, 2, 2},
                {9, 0, 2},
                {2, 2, 2},
                {4, 3, 3}
            };
            available = {3, 3, 2};
            logger().info("InputHandler", "Loaded preset example 1 (Small)");
            return true;

        case 2:  // Medium example
            num_processes = 3;
            num_resources = 3;
            allocation = {
                {0, 1, 0},
                {2, 0, 0},
                {3, 0, 2}
            };
            maximum = {
                {7, 5, 3},
                {3, 2, 2},
                {9, 0, 2}
            };
            available = {3, 3, 2};
            logger().info("InputHandler", "Loaded preset example 2 (Medium)");
            return true;

        case 3:  // Safe state
            num_processes = 4;
            num_resources = 3;
            allocation = {
                {0, 0, 1},
                {2, 0, 0},
                {3, 0, 2},
                {2, 1, 1}
            };
            maximum = {
                {7, 5, 3},
                {3, 2, 2},
                {9, 0, 2},
                {2, 2, 2}
            };
            available = {3, 3, 2};
            logger().info("InputHandler", "Loaded preset example 3 (Safe)");
            return true;

        case 4:  // Unsafe potential
            num_processes = 3;
            num_resources = 2;
            allocation = {
                {1, 0},
                {1, 1},
                {1, 1}
            };
            maximum = {
                {4, 3},
                {2, 2},
                {3, 3}
            };
            available = {0, 0};
            logger().info("InputHandler", "Loaded preset example 4 (Unsafe)");
            return true;

        case 5:  // Custom (user input)
            return true;

        default:
            logger().warning("InputHandler", "Invalid preset choice: " + std::to_string(choice));
            return false;
    }
}
