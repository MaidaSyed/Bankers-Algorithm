/*
 * gui/main.cpp - GTK3 Application entry point
 *
 * Banker's Algorithm Deadlock Avoidance Simulator
 * Professional GUI Application
 */

#include <gtk/gtk.h>
#include <iostream>
#include <memory>
#include "banker.h"
#include "request_handler.h"
#include "logger.h"
#include "main_window.h"
#include "input_handler.h"

int main(int argc, char* argv[]) {
    try {
        // Initialize logger
        LoggerGuard logger_guard("./logs", true, false);

        // Initialize GTK
        gtk_init(&argc, &argv);

        logger().info("GUI", "Application started");

        // Ask user for setup method
        std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
        std::cout << "║        BANKER'S ALGORITHM SIMULATOR - SETUP            ║\n";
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
        } else {
            // Load preset
            if (!InputHandler::loadPresetExample(choice, num_processes, num_resources,
                                                 allocation, maximum, available)) {
                std::cerr << "Failed to load preset\n";
                return 1;
            }
        }

        // Create Banker System with user/preset data
        auto system = std::make_unique<BankerSystem>(num_processes, num_resources);

        if (!system->initialize(allocation, maximum, available)) {
            std::cerr << "Failed to initialize Banker System" << std::endl;
            logger().error("GUI", "System initialization failed");
            return 1;
        }

        logger().info("GUI", "Banker System initialized successfully with user input");

        // Create Request Handler
        auto handler = std::make_unique<RequestHandler>(*system);

        // Create and show main window
        auto window = std::make_unique<MainWindow>(*system, *handler);

        logger().info("GUI", "Main window created and displayed");

        // Run GTK main loop
        gtk_main();

        logger().info("GUI", "Application closed");

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
}
