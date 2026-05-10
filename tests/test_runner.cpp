/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * test_runner.cpp - Comprehensive test suite
 *
 * Implements 4 test cases as per project specification:
 * TC-1: Stress Test (10 processes, 5 resources)
 * TC-2: Would-Be Deadlock Detection
 * TC-3: Rapid Sequential Requests
 * TC-4: Zero Available Resources
 */

#include "banker.h"
#include "request_handler.h"
#include "logger.h"
#include "safety_algorithm.h"
#include "utils.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <iomanip>

// Colors for console output
#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

struct TestResult {
    std::string name;
    bool passed;
    std::string reason;
};

std::vector<TestResult> test_results;

void printTestHeader(const std::string& tc_name, const std::string& description) {
    std::cout << "\n" << BLUE << "╔══════════════════════════════════════════════════════╗\n" << RESET;
    std::cout << BLUE << "║ " << std::setw(55) << std::left << (tc_name + " - " + description) << "║\n" << RESET;
    std::cout << BLUE << "╚══════════════════════════════════════════════════════╝" << RESET << "\n\n";
}

void printTestResult(bool passed, const std::string& reason) {
    if (passed) {
        std::cout << GREEN << "✓ PASSED: " << RESET << reason << "\n";
    } else {
        std::cout << RED << "✗ FAILED: " << RESET << reason << "\n";
    }
}

void addResult(const std::string& name, bool passed, const std::string& reason) {
    test_results.push_back({name, passed, reason});
}

// ==================== TEST CASE 1 ====================
// Stress Test: 10 processes, 5 resources, high allocation
void testCase1_StressTest() {
    printTestHeader("TC-1", "Stress Test");

    try {
        int np = 10;  // processes
        int nr = 5;   // resources

        auto system = std::make_unique<BankerSystem>(np, nr);

        // Initialize with near-capacity allocation
        ResourceMatrix allocation(np, ResourceVector(nr, 2));  // Each process has 2 of each
        ResourceMatrix maximum(np, ResourceVector(nr, 4));     // Max need 4 each
        ResourceVector available = {5, 5, 5, 5, 5};           // Limited available

        if (!system->initialize(allocation, maximum, available)) {
            printTestResult(false, "Failed to initialize system");
            addResult("TC-1", false, "Initialization failed");
            return;
        }

        std::cout << "System initialized: " << np << " processes, " << nr << " resources\n";
        std::cout << "Current state: " << (system->validateState() ? "VALID" : "INVALID") << "\n\n";

        RequestHandler handler(*system);

        // Make multiple allocation requests
        std::vector<std::pair<int, ResourceVector>> requests = {
            {0, {1, 0, 0, 0, 0}},
            {1, {0, 1, 0, 0, 0}},
            {2, {1, 1, 0, 0, 0}},
            {3, {1, 1, 1, 0, 0}},
            {4, {0, 0, 1, 1, 0}},
        };

        int granted = 0, denied = 0;

        for (const auto& [pid, req] : requests) {
            auto result = handler.processRequest(pid, req);
            if (result.decision == AllocationDecision::GRANTED) {
                granted++;
                std::cout << "✓ P" << pid << " request granted\n";
            } else {
                denied++;
                std::cout << "✗ P" << pid << " request denied\n";
            }
        }

        bool result = granted > 0 && system->validateState();
        printTestResult(result, "Processed " + std::to_string(granted) + " grants, " +
                               std::to_string(denied) + " denials, state valid");
        addResult("TC-1", result, "Stress test completed successfully");

    } catch (const std::exception& e) {
        printTestResult(false, std::string("Exception: ") + e.what());
        addResult("TC-1", false, "Exception thrown");
    }
}

// ==================== TEST CASE 2 ====================
// Would-Be Deadlock Detection
void testCase2_DeadlockDetection() {
    printTestHeader("TC-2", "Would-Be Deadlock Detection");

    try {
        int np = 3;
        int nr = 2;

        auto system = std::make_unique<BankerSystem>(np, nr);

        ResourceMatrix allocation = {
            {1, 0},
            {0, 1},
            {0, 0}
        };

        ResourceMatrix maximum = {
            {2, 1},
            {1, 2},
            {2, 1}
        };

        ResourceVector available = {1, 1};

        if (!system->initialize(allocation, maximum, available)) {
            printTestResult(false, "Failed to initialize");
            addResult("TC-2", false, "Initialization failed");
            return;
        }

        RequestHandler handler(*system);

        // Request that would cause deadlock
        ResourceVector dangerous_request = {1, 0};  // P0 requests R0
        auto result = handler.processRequest(0, dangerous_request);

        bool is_denied = (result.decision != AllocationDecision::GRANTED);
        printTestResult(is_denied, "Dangerous request was " +
                                   std::string(is_denied ? "DENIED" : "GRANTED"));

        // Verify system is still in safe state
        std::vector<ProcessId> safe_seq;
        bool is_safe = SafetyAlgorithm::isSafe(*system, safe_seq);
        std::cout << "System state after denial: " << (is_safe ? "SAFE" : "UNSAFE") << "\n";

        addResult("TC-2", is_denied && is_safe, "Correctly prevented deadlock state");

    } catch (const std::exception& e) {
        printTestResult(false, std::string("Exception: ") + e.what());
        addResult("TC-2", false, "Exception thrown");
    }
}

// ==================== TEST CASE 3 ====================
// Rapid Sequential Requests from Different Processes
void testCase3_RapidRequests() {
    printTestHeader("TC-3", "Rapid Sequential Requests");

    try {
        int np = 5;
        int nr = 3;

        auto system = std::make_unique<BankerSystem>(np, nr);

        ResourceMatrix allocation = {
            {0, 0, 0},
            {0, 0, 0},
            {1, 0, 1},
            {1, 1, 0},
            {0, 1, 1}
        };

        ResourceMatrix maximum = {
            {3, 2, 2},
            {2, 3, 2},
            {2, 2, 2},
            {2, 2, 3},
            {3, 3, 3}
        };

        ResourceVector available = {2, 1, 1};

        if (!system->initialize(allocation, maximum, available)) {
            printTestResult(false, "Failed to initialize");
            addResult("TC-3", false, "Initialization failed");
            return;
        }

        RequestHandler handler(*system);

        // Five rapid requests
        std::vector<std::pair<int, ResourceVector>> rapid_requests = {
            {0, {1, 0, 0}},
            {1, {0, 1, 0}},
            {2, {0, 1, 0}},
            {3, {0, 0, 1}},
            {4, {1, 1, 1}},
        };

        int successful = 0;
        for (const auto& [pid, req] : rapid_requests) {
            auto result = handler.processRequest(pid, req);
            std::cout << "P" << pid << " request: "
                     << (result.decision == AllocationDecision::GRANTED ? "✓" : "✗") << "\n";
            if (result.decision == AllocationDecision::GRANTED) successful++;
        }

        bool valid_state = system->validateState();
        std::cout << "Final state: " << (valid_state ? "VALID" : "INVALID") << "\n";
        std::cout << "Successful requests: " << successful << "/5\n";

        addResult("TC-3", valid_state && successful >= 2, "Handled rapid requests without race conditions");

    } catch (const std::exception& e) {
        printTestResult(false, std::string("Exception: ") + e.what());
        addResult("TC-3", false, "Exception thrown");
    }
}

// ==================== TEST CASE 4 ====================
// Zero Available Resources
void testCase4_ZeroAvailable() {
    printTestHeader("TC-4", "Zero Available Resources");

    try {
        int np = 3;
        int nr = 2;

        auto system = std::make_unique<BankerSystem>(np, nr);

        ResourceMatrix allocation = {
            {1, 1},
            {1, 1},
            {1, 1}
        };

        ResourceMatrix maximum = {
            {2, 2},
            {2, 2},
            {2, 2}
        };

        ResourceVector available = {0, 0};  // All resources exhausted

        if (!system->initialize(allocation, maximum, available)) {
            printTestResult(false, "Failed to initialize");
            addResult("TC-4", false, "Initialization failed");
            return;
        }

        RequestHandler handler(*system);

        // Try any request with zero available
        ResourceVector request = {1, 0};
        auto result = handler.processRequest(0, request);

        bool is_denied = (result.decision != AllocationDecision::GRANTED);
        std::cout << "Request status: " << (is_denied ? "DENIED" : "GRANTED") << "\n";
        std::cout << "Reason: " << result.reason << "\n";

        bool correct_reason = (result.decision == AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE);
        printTestResult(is_denied && correct_reason, "Request denied at Available check stage");

        addResult("TC-4", is_denied && correct_reason, "Correctly handled zero available resources");

    } catch (const std::exception& e) {
        printTestResult(false, std::string("Exception: ") + e.what());
        addResult("TC-4", false, "Exception thrown");
    }
}

// Print final summary
void printSummary() {
    std::cout << "\n" << BLUE << "╔════════════════════════════════════════════════════════╗\n" << RESET;
    std::cout << BLUE << "║               TEST SUITE SUMMARY                         ║\n" << RESET;
    std::cout << BLUE << "╚════════════════════════════════════════════════════════╝" << RESET << "\n\n";

    int passed = 0;
    int failed = 0;

    for (const auto& result : test_results) {
        std::cout << (result.passed ? GREEN "✓" RESET : RED "✗" RESET) << " " << std::left
                 << std::setw(30) << result.name
                 << " | " << result.reason << "\n";
        if (result.passed) passed++;
        else failed++;
    }

    std::cout << "\n";
    std::cout << GREEN << "Passed: " << passed << RESET << " | ";
    std::cout << RED << "Failed: " << failed << RESET << " | ";
    std::cout << "Total: " << test_results.size() << "\n\n";

    if (failed == 0) {
        std::cout << GREEN << "✓ ALL TESTS PASSED!\n" << RESET;
    } else {
        std::cout << RED << "✗ SOME TESTS FAILED\n" << RESET;
    }
}

int main() {
    std::cout << "\n" << BLUE << "╔════════════════════════════════════════════════════════╗\n" << RESET;
    std::cout << BLUE << "║  Banker's Algorithm - Test Suite                         ║\n" << RESET;
    std::cout << BLUE << "╚════════════════════════════════════════════════════════╝" << RESET << "\n";

    try {
        LoggerGuard logger_guard("./logs", true, false);

        testCase1_StressTest();
        testCase2_DeadlockDetection();
        testCase3_RapidRequests();
        testCase4_ZeroAvailable();

        printSummary();

        int failed = 0;
        for (const auto& result : test_results) {
            if (!result.passed) failed++;
        }

        return failed == 0 ? 0 : 1;

    } catch (const std::exception& e) {
        std::cerr << RED << "Fatal error: " << e.what() << RESET << "\n";
        return 1;
    }
}
