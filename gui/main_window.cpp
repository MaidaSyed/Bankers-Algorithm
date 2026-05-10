/*
 * gui/main_window.cpp - Main window implementation
 */

#include "main_window.h"
#include "matrix_display.h"
#include "request_form.h"
#include "status_banner.h"
#include "log_viewer.h"
#include "utils.h"
#include "safety_algorithm.h"
#include "logger.h"
#include <iostream>

MainWindow::MainWindow(BankerSystem& system, RequestHandler& handler)
    : system_(system), handler_(handler), window_(nullptr),
      matrix_display_(nullptr), request_form_(nullptr),
      status_banner_(nullptr), log_viewer_(nullptr) {

    window_ = GTK_WINDOW(gtk_window_new(GTK_WINDOW_TOPLEVEL));
    gtk_window_set_title(window_, "Banker's Algorithm - Deadlock Avoidance Simulator");
    gtk_window_set_default_size(window_, 1400, 900);
    gtk_window_set_position(window_, GTK_WIN_POS_CENTER);

    // Set window icon if available
    gtk_window_set_type_hint(window_, GDK_WINDOW_TYPE_HINT_NORMAL);

    buildUI();
    setupStyleSheet();
    connectSignals();

    // Initialize display with current system state
    refresh();

    logMessage("Application started");
}

MainWindow::~MainWindow() {
    // Components are freed automatically via unique_ptr
}

void MainWindow::buildUI() {
    // Main container
    main_container_ = GTK_BOX(gtk_box_new(GTK_ORIENTATION_VERTICAL, 0));
    gtk_container_add(GTK_CONTAINER(window_), GTK_WIDGET(main_container_));

    // === TOP SECTION: Matrices + Request Form ===
    top_container_ = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10));
    gtk_box_set_homogeneous(top_container_, TRUE);
    gtk_container_set_border_width(GTK_CONTAINER(top_container_), 10);
    gtk_box_pack_start(GTK_BOX(main_container_), GTK_WIDGET(top_container_),
                      TRUE, TRUE, 0);

    // Left: Matrix Display
    matrix_display_ = std::make_unique<MatrixDisplay>(
        system_.getNumProcesses(), system_.getNumResources());
    gtk_box_pack_start(top_container_, matrix_display_->getWidget(),
                      TRUE, TRUE, 0);

    // Right: Request Form
    request_form_ = std::make_unique<RequestForm>(
        system_.getNumProcesses(), system_.getNumResources());

    // Set up request callback
    request_form_->setRequestCallback(
        [this](ProcessId pid, const ResourceVector& req) {
            auto result = handler_.processRequest(pid, req);
            
            std::string msg = "P" + std::to_string(pid) + " request: ";
            std::string req_str = "[";
            for (size_t i = 0; i < req.size(); ++i) {
                req_str += std::to_string(req[i]);
                if (i < req.size() - 1) req_str += ", ";
            }
            req_str += "]";
            
            switch (result.decision) {
                case AllocationDecision::GRANTED:
                    msg += "✓ GRANTED";
                    granted_count_++;
                    logMessage(msg, false);
                    break;
                case AllocationDecision::DENIED_INSUFFICIENT_AVAILABLE:
                    msg += "✗ DENIED (insufficient)";
                    denied_count_++;
                    logMessage(msg, true);
                    break;
                case AllocationDecision::DENIED_WOULD_EXCEED_NEED:
                    msg += "✗ DENIED (exceeds need)";
                    denied_count_++;
                    logMessage(msg, true);
                    break;
                case AllocationDecision::DENIED_UNSAFE_STATE:
                    msg += "✗ DENIED (unsafe)";
                    denied_count_++;
                    logMessage(msg, true);
                    break;
                case AllocationDecision::ERROR:
                    msg += "✗ ERROR";
                    denied_count_++;
                    logMessage(msg, true);
                    break;
            }

            // If a process completed and resources were released, update executed sequence display
            if (result.reason.find("Process completed") != std::string::npos) {
                if (status_banner_) {
                    status_banner_->appendExecutedProcess(pid);
                }
            }

            refresh();
        });

    gtk_box_pack_start(top_container_, request_form_->getWidget(),
                      FALSE, FALSE, 0);

    // === MIDDLE SECTION: Status Banner ===
    middle_container_ = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0));
    gtk_container_set_border_width(GTK_CONTAINER(middle_container_), 10);
    gtk_box_pack_start(GTK_BOX(main_container_), GTK_WIDGET(middle_container_),
                      FALSE, FALSE, 0);

    status_banner_ = std::make_unique<StatusBanner>();
    gtk_box_pack_start(middle_container_, status_banner_->getWidget(),
                      TRUE, TRUE, 0);

    // === CONTROL BAR: Reset Button ===
    GtkBox* control_bar = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10));
    gtk_container_set_border_width(GTK_CONTAINER(control_bar), 10);
    gtk_box_pack_start(GTK_BOX(main_container_), GTK_WIDGET(control_bar),
                      FALSE, FALSE, 0);

    GtkButton* reset_button = GTK_BUTTON(gtk_button_new_with_label("🔄 Reset System"));
    g_signal_connect_swapped(reset_button, "clicked",
                            G_CALLBACK(+[](MainWindow* self) { self->resetSystem(); }),
                            this);
    gtk_box_pack_end(control_bar, GTK_WIDGET(reset_button), FALSE, FALSE, 0);

    // === BOTTOM SECTION: Log Viewer ===
    GtkLabel* log_label = GTK_LABEL(gtk_label_new("Event Log"));
    gtk_container_set_border_width(GTK_CONTAINER(log_label), 5);
    gtk_box_pack_start(GTK_BOX(main_container_), GTK_WIDGET(log_label),
                      FALSE, FALSE, 0);

    log_viewer_ = std::make_unique<LogViewer>();
    gtk_container_set_border_width(GTK_CONTAINER(log_viewer_->getWidget()), 10);
    gtk_box_pack_start(GTK_BOX(main_container_), log_viewer_->getWidget(),
                      TRUE, TRUE, 0);

    gtk_widget_show_all(GTK_WIDGET(window_));
}

void MainWindow::setupStyleSheet() {
    // Modern CSS styling
    const char* css = R"(
        * {
            font-family: "Ubuntu", "Segoe UI", sans-serif;
        }
        
        window {
            background-color: #f5f5f5;
        }
        
        label {
            color: #333333;
        }
        
        entry {
            background-color: white;
            color: #333333;
            border: 1px solid #ddd;
            border-radius: 4px;
            padding: 8px;
        }
        
        button {
            background-color: #2196F3;
            color: white;
            border: none;
            border-radius: 4px;
            padding: 10px 20px;
            font-weight: bold;
        }
        
        button:hover {
            background-color: #1976D2;
        }
        
        button:active {
            background-color: #1565C0;
        }
        
        .safe-indicator {
            background-color: #4CAF50;
            color: white;
            font-weight: bold;
            border-radius: 8px;
            padding: 15px;
        }
        
        .unsafe-indicator {
            background-color: #F44336;
            color: white;
            font-weight: bold;
            border-radius: 8px;
            padding: 15px;
        }
    )";

    GtkCssProvider* provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css, -1, nullptr);
    
    GtkStyleContext* context = gtk_widget_get_style_context(GTK_WIDGET(window_));
    gtk_style_context_add_provider(context,
                                    GTK_STYLE_PROVIDER(provider),
                                    GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    g_object_unref(provider);
}

void MainWindow::connectSignals() {
    g_signal_connect(window_, "destroy", G_CALLBACK(onWindowDestroy), this);
}

void MainWindow::refresh() {
    auto state = handler_.getSystemState();
    state.is_safe = SafetyAlgorithm::isSafe(system_, state.safe_sequence);

    matrix_display_->updateState(state.allocation, state.maximum, state.need, state.available);
    status_banner_->updateStatus(state.is_safe, state.safe_sequence);
    status_banner_->updateStatistics(granted_count_, denied_count_);
}

void MainWindow::showError(const std::string& title, const std::string& message) {
    GtkWidget* dialog = gtk_message_dialog_new(
        window_,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_ERROR,
        GTK_BUTTONS_OK,
        "%s",
        message.c_str());

    gtk_window_set_title(GTK_WINDOW(dialog), title.c_str());
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void MainWindow::showInfo(const std::string& title, const std::string& message) {
    GtkWidget* dialog = gtk_message_dialog_new(
        window_,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s",
        message.c_str());

    gtk_window_set_title(GTK_WINDOW(dialog), title.c_str());
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void MainWindow::logMessage(const std::string& message, bool is_error) {
    if (log_viewer_) {
        log_viewer_->appendLog(message, is_error);
    }
    logger().log(is_error ? LogLevel::WARNING : LogLevel::INFO, "GUI", message);
}

void MainWindow::resetSystem() {
    // Default initial matrices for reset
    ResourceMatrix allocation = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    ResourceMatrix maximum = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    ResourceVector available = {3, 3, 2};

    // Reset the banker system to initial state
    if (!system_.initialize(allocation, maximum, available)) {
        showError("Reset Failed", "Failed to reset system to initial state");
        return;
    }
    
    // Reset request counters
    granted_count_ = 0;
    denied_count_ = 0;
    
    // Clear log viewer
    if (log_viewer_) {
        log_viewer_->clear();
    }

    // Clear executed sequence display
    if (status_banner_) {
        status_banner_->clearExecutedSequence();
    }
    
    // Refresh all displays
    refresh();
    
    // Log the reset action
    logMessage("System reset to initial state");
}

void MainWindow::onWindowDestroy(GtkWindow* window, gpointer user_data) {
    gtk_main_quit();
}
