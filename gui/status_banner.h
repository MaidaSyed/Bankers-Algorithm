/*
 * gui/status_banner.h - System status display banner
 */

#pragma once

#include <memory>
#include <vector>
#include <string>
#include "types.h"
#include <gtk/gtk.h>

/**
 * @class StatusBanner
 * @brief Displays current system safety status and safe sequence
 *
 * Features:
 * - Large, prominent SAFE/UNSAFE indicator
 * - Color-coded (green for safe, red for unsafe)
 * - Live safe sequence display
 * - Statistics counters
 */
class StatusBanner {
public:
    /**
     * @brief Constructor
     */
    StatusBanner();

    /**
     * @brief Destructor
     */
    ~StatusBanner();

    /**
     * @brief Get the main container widget
     * @return GtkWidget pointer
     */
    GtkWidget* getWidget() const { return container_; }

    /**
     * @brief Update status display
     * @param is_safe true if system is safe
     * @param safe_sequence Safe sequence if available
     */
    void updateStatus(bool is_safe, const std::vector<int>& safe_sequence);

    /**
     * @brief Update statistics
     * @param granted_count Number of granted requests
     * @param denied_count Number of denied requests
     */
    void updateStatistics(int granted_count, int denied_count);

    /**
     * @brief Append a completed process to the executed sequence display
     */
    void appendExecutedProcess(int process_id);

    /**
     * @brief Clear the executed sequence display
     */
    void clearExecutedSequence();

private:
    GtkWidget* container_;
    GtkLabel* status_label_;
    GtkLabel* sequence_label_;
    GtkLabel* executed_sequence_label_;
    GtkLabel* stats_label_;
    GtkBox* banner_box_;

    void buildUI();
    void applyStatusStyling(bool is_safe);
};
