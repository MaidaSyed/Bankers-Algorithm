/*
 * gui/log_viewer.h - Live log viewing panel
 */

#pragma once

#include <string>
#include <memory>
#include <vector>
#include "types.h"
#include <gtk/gtk.h>

/**
 * @class LogViewer
 * @brief Displays live timestamped log entries
 *
 * Features:
 * - Scrollable text view
 * - Timestamped entries with microsecond precision
 * - Color-coded by log level
 * - Auto-scroll to latest
 * - Clear button
 * - Search capability
 */
class LogViewer {
public:
    /**
     * @brief Constructor
     */
    LogViewer();

    /**
     * @brief Destructor
     */
    ~LogViewer();

    /**
     * @brief Get the main container widget
     * @return GtkWidget pointer
     */
    GtkWidget* getWidget() const { return container_; }

    /**
     * @brief Append a log entry
     * @param message Message to append
     * @param is_error true if error/warning, false for info
     */
    void appendLog(const std::string& message, bool is_error = false);

    /**
     * @brief Clear all logs
     */
    void clear();

    /**
     * @brief Scroll to bottom
     */
    void scrollToBottom();

    /**
     * @brief Set auto-scroll enabled/disabled
     * @param enabled true to auto-scroll
     */
    void setAutoScroll(bool enabled) { auto_scroll_ = enabled; }

private:
    GtkWidget* container_;
    GtkTextView* text_view_;
    GtkTextBuffer* text_buffer_;
    GtkScrolledWindow* scrolled_window_;
    GtkButton* clear_button_;

    GtkTextTag* error_tag_;
    GtkTextTag* info_tag_;
    GtkTextTag* timestamp_tag_;

    bool auto_scroll_ = true;
    int line_count_ = 0;
    static const int MAX_LINES = 1000;  // Limit to prevent memory issues

    void buildUI();
    void setupTags();
    void onClearClicked();
    void pruneLinesIfNeeded();
};
