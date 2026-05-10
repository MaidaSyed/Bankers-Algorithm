/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * utils.cpp - Utility implementations
 */

#include "utils.h"
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace utils {

// ==================== Vector Operations ====================

ResourceVector vectorAdd(const ResourceVector& a, const ResourceVector& b) {
    if (a.size() != b.size()) {
        return ResourceVector();
    }
    ResourceVector result(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }
    return result;
}

ResourceVector vectorSub(const ResourceVector& a, const ResourceVector& b) {
    if (a.size() != b.size()) {
        return ResourceVector();
    }
    ResourceVector result(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] - b[i];
    }
    return result;
}

bool vectorLessOrEqual(const ResourceVector& a, const ResourceVector& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] > b[i]) {
            return false;
        }
    }
    return true;
}

bool vectorEqual(const ResourceVector& a, const ResourceVector& b) {
    if (a.size() != b.size()) {
        return false;
    }
    return std::equal(a.begin(), a.end(), b.begin());
}

ResourceVector vectorCopy(const ResourceVector& src) {
    return ResourceVector(src);
}

ResourceVector vectorFill(size_t size, int value) {
    return ResourceVector(size, value);
}

// ==================== Matrix Operations ====================

ResourceMatrix matrixCopy(const ResourceMatrix& src) {
    ResourceMatrix result;
    for (const auto& row : src) {
        result.push_back(vectorCopy(row));
    }
    return result;
}

ResourceMatrix matrixAdd(const ResourceMatrix& a, const ResourceMatrix& b) {
    if (a.size() != b.size() || a.empty()) {
        return ResourceMatrix();
    }
    if (a[0].size() != b[0].size()) {
        return ResourceMatrix();
    }

    ResourceMatrix result;
    for (size_t i = 0; i < a.size(); ++i) {
        result.push_back(vectorAdd(a[i], b[i]));
    }
    return result;
}

ResourceMatrix matrixSub(const ResourceMatrix& a, const ResourceMatrix& b) {
    if (a.size() != b.size() || a.empty()) {
        return ResourceMatrix();
    }
    if (a[0].size() != b[0].size()) {
        return ResourceMatrix();
    }

    ResourceMatrix result;
    for (size_t i = 0; i < a.size(); ++i) {
        result.push_back(vectorSub(a[i], b[i]));
    }
    return result;
}

ResourceVector getMatrixRow(const ResourceMatrix& matrix, int row) {
    if (row < 0 || row >= static_cast<int>(matrix.size())) {
        return ResourceVector();
    }
    return vectorCopy(matrix[row]);
}

bool setMatrixRow(ResourceMatrix& matrix, int row, const ResourceVector& values) {
    if (row < 0 || row >= static_cast<int>(matrix.size())) {
        return false;
    }
    if (values.size() != matrix[row].size()) {
        return false;
    }
    matrix[row] = vectorCopy(values);
    return true;
}

// ==================== Formatting ====================

std::string formatVector(const ResourceVector& vec, const std::string& name) {
    std::stringstream ss;
    if (!name.empty()) {
        ss << name << " = ";
    }
    ss << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        ss << vec[i];
        if (i < vec.size() - 1) ss << ", ";
    }
    ss << "]";
    return ss.str();
}

std::string formatMatrix(const ResourceMatrix& matrix,
                         const std::string& name,
                         const std::vector<std::string>& row_labels,
                         const std::vector<std::string>& col_labels) {
    if (matrix.empty()) {
        return name + " (empty)";
    }

    std::stringstream ss;
    if (!name.empty()) {
        ss << name << ":\n";
    }

    size_t rows = matrix.size();
    size_t cols = matrix[0].size();

    // Column headers
    ss << std::setw(10) << " ";
    for (size_t j = 0; j < cols; ++j) {
        if (j < col_labels.size()) {
            ss << std::setw(8) << col_labels[j];
        } else {
            ss << std::setw(8) << ("R" + std::to_string(j));
        }
    }
    ss << "\n";

    // Rows
    for (size_t i = 0; i < rows; ++i) {
        if (i < row_labels.size()) {
            ss << std::setw(10) << row_labels[i];
        } else {
            ss << std::setw(10) << ("P" + std::to_string(i));
        }

        for (size_t j = 0; j < cols; ++j) {
            ss << std::setw(8) << matrix[i][j];
        }
        ss << "\n";
    }

    return ss.str();
}

std::string formatSequence(const std::vector<ProcessId>& sequence) {
    if (sequence.empty()) {
        return "empty";
    }

    std::stringstream ss;
    for (size_t i = 0; i < sequence.size(); ++i) {
        ss << "P" << sequence[i];
        if (i < sequence.size() - 1) ss << " → ";
    }
    return ss.str();
}

std::string formatSystemState(const SystemState& state) {
    std::stringstream ss;
    ss << "\n=== System State ===\n";
    ss << "State ID: " << state.state_id << "\n";
    ss << "Safe: " << (state.is_safe ? "YES" : "NO") << "\n";
    if (state.is_safe && !state.safe_sequence.empty()) {
        ss << "Safe Sequence: " << formatSequence(state.safe_sequence) << "\n";
    }
    ss << "\n" << formatMatrix(state.allocation, "Allocation");
    ss << "\n" << formatMatrix(state.maximum, "Maximum");
    ss << "\n" << formatMatrix(state.need, "Need");
    ss << "\n" << formatVector(state.available, "Available");
    return ss.str();
}

std::string formatAllocationResult(const AllocationResult& result) {
    std::stringstream ss;
    ss << "\n=== Allocation Result ===\n";
    ss << "Process: P" << result.process_id << "\n";
    ss << "Request: " << formatVector(result.request_vector) << "\n";
    ss << "Decision: ";
    
    switch (result.decision) {
        case AllocationDecision::GRANTED:
            ss << "GRANTED\n";
            break;
        case AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE:
            ss << "DENIED (insufficient available)\n";
            break;
        case AllocationDecision::DENIED_WOULD_EXCEED_NEED:
            ss << "DENIED (exceeds need)\n";
            break;
        case AllocationDecision::DENIED_UNSAFE_STATE:
            ss << "DENIED (unsafe state)\n";
            break;
        case AllocationDecision::ERROR:
            ss << "ERROR\n";
            break;
    }

    ss << "Reason: " << result.reason << "\n";
    if (!result.safe_sequence.empty()) {
        ss << "Safe Sequence: " << formatSequence(result.safe_sequence) << "\n";
    }
    ss << "Computation Time: " << result.computation_time_us << " μs\n";

    return ss.str();
}

// ==================== Validation ====================

bool isNonNegativeVector(const ResourceVector& vec) {
    for (int val : vec) {
        if (val < 0) return false;
    }
    return true;
}

bool isNonNegativeMatrix(const ResourceMatrix& matrix) {
    for (const auto& row : matrix) {
        if (!isNonNegativeVector(row)) return false;
    }
    return true;
}

bool checkMatrixDimensions(const ResourceMatrix& matrix, int rows, int cols) {
    if (static_cast<int>(matrix.size()) != rows) return false;
    for (const auto& row : matrix) {
        if (static_cast<int>(row.size()) != cols) return false;
    }
    return true;
}

} // namespace utils
