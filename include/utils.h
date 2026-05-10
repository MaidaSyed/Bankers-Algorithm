/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * utils.h - Utility functions for matrix/vector operations and formatting
 *
 * Provides helper functions for matrix manipulation, vector operations,
 * and formatting for display/logging.
 */

#pragma once

#include "types.h"
#include <string>
#include <vector>

/**
 * @namespace utils
 * @brief Utility functions for matrix and vector operations
 */
namespace utils {

    // ==================== Vector Operations ====================

    /**
     * @brief Add two vectors: result = a + b
     * @param a First vector
     * @param b Second vector
     * @return Sum vector, empty if dimension mismatch
     */
    ResourceVector vectorAdd(const ResourceVector& a, const ResourceVector& b);

    /**
     * @brief Subtract two vectors: result = a - b
     * @param a First vector
     * @param b Second vector
     * @return Difference vector, empty if dimension mismatch
     */
    ResourceVector vectorSub(const ResourceVector& a, const ResourceVector& b);

    /**
     * @brief Check if vector a <= vector b (element-wise)
     * @param a Vector a
     * @param b Vector b
     * @return true if a <= b, false otherwise or if dimensions mismatch
     */
    bool vectorLessOrEqual(const ResourceVector& a, const ResourceVector& b);

    /**
     * @brief Check vector equality
     * @param a Vector a
     * @param b Vector b
     * @return true if vectors are equal
     */
    bool vectorEqual(const ResourceVector& a, const ResourceVector& b);

    /**
     * @brief Copy a vector
     * @param src Source vector
     * @return Copy of source vector
     */
    ResourceVector vectorCopy(const ResourceVector& src);

    /**
     * @brief Fill vector with value
     * @param size Size of vector
     * @param value Value to fill
     * @return Vector filled with value
     */
    ResourceVector vectorFill(size_t size, int value);

    // ==================== Matrix Operations ====================

    /**
     * @brief Copy a matrix
     * @param src Source matrix
     * @return Copy of source matrix
     */
    ResourceMatrix matrixCopy(const ResourceMatrix& src);

    /**
     * @brief Add corresponding rows: result[i] = a[i] + b[i]
     * @param a First matrix
     * @param b Second matrix
     * @return Result matrix, empty if dimension mismatch
     */
    ResourceMatrix matrixAdd(const ResourceMatrix& a, const ResourceMatrix& b);

    /**
     * @brief Subtract corresponding rows: result[i] = a[i] - b[i]
     * @param a First matrix
     * @param b Second matrix
     * @return Result matrix, empty if dimension mismatch
     */
    ResourceMatrix matrixSub(const ResourceMatrix& a, const ResourceMatrix& b);

    /**
     * @brief Get row i of matrix
     * @param matrix Source matrix
     * @param row Row index
     * @return Row vector, empty if out of bounds
     */
    ResourceVector getMatrixRow(const ResourceMatrix& matrix, int row);

    /**
     * @brief Set row i of matrix
     * @param matrix Matrix to modify
     * @param row Row index
     * @param values New row values
     * @return true if successful, false if out of bounds or size mismatch
     */
    bool setMatrixRow(ResourceMatrix& matrix, int row, const ResourceVector& values);

    // ==================== Formatting ====================

    /**
     * @brief Format vector as string: [a, b, c, ...]
     * @param vec Vector to format
     * @param name Optional label for the vector
     * @return Formatted string
     */
    std::string formatVector(const ResourceVector& vec,
                            const std::string& name = "");

    /**
     * @brief Format matrix as string with row/column labels
     * @param matrix Matrix to format
     * @param name Optional label for the matrix
     * @param row_labels Optional labels for rows
     * @param col_labels Optional labels for columns
     * @return Formatted string (table format)
     */
    std::string formatMatrix(const ResourceMatrix& matrix,
                            const std::string& name = "",
                            const std::vector<std::string>& row_labels = {},
                            const std::vector<std::string>& col_labels = {});

    /**
     * @brief Format process sequence as string: P0 -> P1 -> P2
     * @param sequence Process sequence
     * @return Formatted string
     */
    std::string formatSequence(const std::vector<ProcessId>& sequence);

    /**
     * @brief Format system state for display
     * @param state System state to format
     * @return Formatted string representation
     */
    std::string formatSystemState(const SystemState& state);

    /**
     * @brief Format result for display
     * @param result Allocation result to format
     * @return Formatted string representation
     */
    std::string formatAllocationResult(const AllocationResult& result);

    // ==================== Validation ====================

    /**
     * @brief Check if all vector elements are non-negative
     * @param vec Vector to check
     * @return true if all elements >= 0
     */
    bool isNonNegativeVector(const ResourceVector& vec);

    /**
     * @brief Check if all matrix elements are non-negative
     * @param matrix Matrix to check
     * @return true if all elements >= 0
     */
    bool isNonNegativeMatrix(const ResourceMatrix& matrix);

    /**
     * @brief Check if matrix dimensions are correct
     * @param matrix Matrix to check
     * @param rows Expected rows
     * @param cols Expected columns
     * @return true if dimensions match
     */
    bool checkMatrixDimensions(const ResourceMatrix& matrix, int rows, int cols);

} // namespace utils
