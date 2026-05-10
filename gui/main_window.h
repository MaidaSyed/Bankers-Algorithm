/*
 * Banker's Algorithm Deadlock Avoidance Simulator
 * gui/main_window.h - Main application window
 *
 * Modern GTK3 interface with professional layout and styling
 */

#pragma once

#include <memory>
#include <string>
#include "types.h"
#include "banker.h"
#include "request_handler.h"
#include <gtk/gtk.h>

// Forward declarations
class MatrixDisplay;
class RequestForm;
class StatusBanner;
class LogViewer;

/**
 * @class MainWindow
 * @brief Main application window managing all GUI components
 *
 * Provides a professional, modern interface with:
 * - Matrix display panel (top-left)
 * - Request form (top-right)
 * - Status banner (middle)
 * - Live log viewer (bottom)
 * - Professional color scheme and typography
 */
class MainWindow {
public:
    /**
     * @brief Create and initialize main window
     *
     * @param system The banker system instance
     * @param handler The request handler instance
     */
    MainWindow(BankerSystem& system, RequestHandler& handler);

    /**
     * @brief Destructor
     */
    ~MainWindow();

    /**
     * @brief Get the GTK window widget
     * @return GtkWindow pointer
     */
    GtkWindow* getWindow() const { return window_; }

    /**
     * @brief Refresh all displayed data
     * Called after system state changes
     */
    void refresh();

    /**
     * @brief Show an error dialog
     * @param title Dialog title
     * @param message Error message
     */
    void showError(const std::string& title, const std::string& message);

    /**
     * @brief Show an info dialog
     * @param title Dialog title
     * @param message Info message
     */
    void showInfo(const std::string& title, const std::string& message);

    /**
     * @brief Log a message to the log viewer
     * @param message Message to log
     * @param is_error true for error styling, false for normal
     */
    void logMessage(const std::string& message, bool is_error = false);

    /**
     * @brief Get log viewer
     * @return LogViewer pointer
     */
    LogViewer* getLogViewer() const { return log_viewer_.get(); }

private:
    // Widget pointers
    GtkWindow* window_;
    GtkBox* main_container_;
    GtkBox* top_container_;
    GtkBox* middle_container_;
    GtkBox* bottom_container_;

    // Sub-components
    std::unique_ptr<MatrixDisplay> matrix_display_;
    std::unique_ptr<RequestForm> request_form_;
    std::unique_ptr<StatusBanner> status_banner_;
    std::unique_ptr<LogViewer> log_viewer_;

    // System references
    BankerSystem& system_;
    RequestHandler& handler_;

    // Request statistics
    int granted_count_ = 0;
    int denied_count_ = 0;

    // Helper methods
    void buildUI();
    void setupStyleSheet();
    void connectSignals();
    void resetSystem();
    static void onWindowDestroy(GtkWindow* window, gpointer user_data);
};
