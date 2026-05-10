/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * batch_processor.cpp - Batch processing mode
 *
 * Processes resource requests from input file without GUI.
 * Useful for testing and demonstration.
 */

#include "banker.h"
#include "request_handler.h"
#include "logger.h"
#include "utils.h"
#include "input_handler.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>

void printHeader() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║     Banker's Algorithm Deadlock Avoidance Simulator                ║\n";
    std::cout << "║                    Batch Processing Mode                           ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void printSystemInfo(const BankerSystem& system) {
    std::cout << "━━━━ System Configuration ━━━━\n";
    std::cout << "Processes: " << system.getNumProcesses() << "\n";
    std::cout << "Resources: " << system.getNumResources() << "\n";
    std::cout << "\n";
}

void printResult(const AllocationResult& result, int request_num) {
    std::cout << "┌─ Request #" << request_num << " ─────────────────────────────────┐\n";
    std::cout << "│ Process: P" << result.process_id << "\n";
    std::cout << "│ Request: " << utils::formatVector(result.request_vector) << "\n";
    std::cout << "│ Status:  ";

    switch (result.decision) {
        case AllocationDecision::GRANTED:
            std::cout << "✓ GRANTED";
            break;
        case AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE:
            std::cout << "✗ DENIED (insufficient available)";
            break;
        case AllocationDecision::DENIED_WOULD_EXCEED_NEED:
            std::cout << "✗ DENIED (exceeds need)";
            break;
        case AllocationDecision::DENIED_UNSAFE_STATE:
            std::cout << "✗ DENIED (would be unsafe)";
            break;
        case AllocationDecision::ERROR:
            std::cout << "✗ ERROR";
            break;
    }

    std::cout << "\n";

    if (!result.safe_sequence.empty() && result.decision == AllocationDecision::GRANTED) {
        std::cout << "│ Safe Seq: " << utils::formatSequence(result.safe_sequence) << "\n";
    }

    std::cout << "│ Time:    " << result.computation_time_us << " μs\n";
    std::cout << "└───────────────────────────────────────────────────────────┘\n\n";
}

int main() {
    printHeader();

    try {
        // Initialize logger
        LoggerGuard logger_guard("./logs", true, false);  // No syslog on Windows

        // Ask user: use preset or custom input
        std::cout << "╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║           SETUP OPTIONS                               ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n\n";
        std::cout << "1. Preset Example 1 (Small - 5 processes, 3 resources)\n";
        std::cout << "2. Preset Example 2 (Medium - 3 processes, 3 resources)\n";
        std::cout << "3. Preset Example 3 (Safe State)\n";
        std::cout << "4. Preset Example 4 (Unsafe Scenario)\n";
        std::cout << "5. Enter Custom Matrices\n";
        std::cout << "\nEnter choice (1-5): ";

        int choice;
        if (!(std::cin >> choice) || choice < 1 || choice > 5) {
            std::cerr << "Invalid choice\n";
            return 1;
        }
        std::cin.ignore(10000, '\n');  // Clear input buffer

        int num_processes, num_resources;
        ResourceMatrix allocation, maximum;
        ResourceVector available;
        
        bool success = false;

        if (choice == 5) {
            // Custom input - get dimensions first
            InputHandler::inputDimensions(num_processes, num_resources);
            auto allocation_opt = InputHandler::inputAllocationMatrix(num_processes, num_resources);
            auto maximum_opt = InputHandler::inputMaximumMatrix(num_processes, num_resources);
            auto available_opt = InputHandler::inputAvailableVector(num_resources);
            
            if (!allocation_opt || !maximum_opt || !available_opt) {
                std::cerr << "Failed to get input\n";
                return 1;
            }
            allocation = *allocation_opt;
            maximum = *maximum_opt;
            available = *available_opt;
            success = true;
        } else {
            // Preset
            success = InputHandler::loadPresetExample(choice, num_processes, num_resources,
                                                      allocation, maximum, available);
            if (!success) {
                std::cerr << "Failed to load preset\n";
                return 1;
            }
            std::cout << "\n✓ Preset example loaded!\n\n";
            std::cout << utils::formatMatrix(allocation, "Allocation Matrix") << "\n";
            std::cout << utils::formatMatrix(maximum, "Maximum Matrix") << "\n";
            std::cout << utils::formatVector(available, "Available Vector") << "\n\n";
        }

        // Create system and initialize
        auto system = std::make_unique<BankerSystem>(num_processes, num_resources);
        printSystemInfo(*system);

        if (!system->initialize(allocation, maximum, available)) {
            std::cerr << "Failed to initialize system\n";
            return 1;
        }

        std::cout << "✓ System initialized successfully!\n\n";

        // Create request handler
        RequestHandler handler(*system);

        // Process requests
        std::cout << "━━━━ Processing Sample Requests ━━━━\n\n";
        std::cout << "Enter requests (format: ProcessID ResourceAmount1 ResourceAmount2 ...)\n";
        std::cout << "Or enter 'X' to skip to final state:\n\n";

        int request_num = 1;
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "X" || line == "x" || line == "Q" || line == "q") {
                break;
            }
            if (line.empty()) continue;

            std::stringstream ss(line);
            int process_id;
            if (!(ss >> process_id)) continue;

            ResourceVector request;
            int val;
            while (ss >> val) {
                request.push_back(val);
            }

            if (request.size() != static_cast<size_t>(num_resources)) {
                std::cout << "  ✗ Wrong number of resources. Expected " << num_resources << "\n";
                continue;
            }

            auto result = handler.processRequest(process_id, request);
            printResult(result, request_num++);
        }

        std::cout << "━━━━ Final System State ━━━━\n\n";
        auto final_state = handler.getSystemState();
        std::cout << utils::formatSystemState(final_state) << "\n";

        logger().info("BatchProcessor", "Processing complete");
        std::cout << "\n✓ Batch processing completed successfully\n";
        std::cout << "Log file: " << logger().getLogFilePath() << "\n\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
