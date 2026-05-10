/*
 * gui/log_viewer.cpp - Log viewer implementation
 */

#include "log_viewer.h"
#include <ctime>
#include <chrono>
#include <sstream>
#include <iomanip>

LogViewer::LogViewer() : container_(nullptr), text_view_(nullptr),
                         text_buffer_(nullptr), scrolled_window_(nullptr),
                         clear_button_(nullptr), error_tag_(nullptr),
                         info_tag_(nullptr), timestamp_tag_(nullptr) {

    container_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(container_), 10);

    buildUI();
    setupTags();
}

LogViewer::~LogViewer() {
    // GTK cleans up
}

void LogViewer::buildUI() {
    // Scrolled window with text view
    scrolled_window_ = GTK_SCROLLED_WINDOW(gtk_scrolled_window_new(nullptr, nullptr));
    gtk_scrolled_window_set_policy(scrolled_window_,
                                   GTK_POLICY_AUTOMATIC,
                                   GTK_POLICY_AUTOMATIC);

    text_view_ = GTK_TEXT_VIEW(gtk_text_view_new());
    gtk_text_view_set_editable(text_view_, FALSE);
    gtk_text_view_set_wrap_mode(text_view_, GTK_WRAP_WORD_CHAR);
    gtk_text_view_set_monospace(text_view_, TRUE);

    text_buffer_ = gtk_text_view_get_buffer(text_view_);

    gtk_container_add(GTK_CONTAINER(scrolled_window_), GTK_WIDGET(text_view_));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(scrolled_window_),
                      TRUE, TRUE, 0);

    // Clear button
    GtkBox* button_box = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0));
    clear_button_ = GTK_BUTTON(gtk_button_new_with_label("Clear Log"));
    g_signal_connect(clear_button_, "clicked",
                    G_CALLBACK(+[](GtkButton* btn, gpointer data) {
                        auto* viewer = static_cast<LogViewer*>(data);
                        viewer->onClearClicked();
                    }), this);
    gtk_box_pack_end(button_box, GTK_WIDGET(clear_button_), FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(button_box), FALSE, FALSE, 0);

    gtk_widget_show_all(container_);
}

void LogViewer::setupTags() {
    error_tag_ = gtk_text_buffer_create_tag(text_buffer_, "error",
                                           "foreground", "#D32F2F",
                                           "weight", PANGO_WEIGHT_BOLD,
                                           nullptr);

    info_tag_ = gtk_text_buffer_create_tag(text_buffer_, "info",
                                          "foreground", "#1976D2",
                                          nullptr);

    timestamp_tag_ = gtk_text_buffer_create_tag(text_buffer_, "timestamp",
                                               "foreground", "#666666",
                                               "style", PANGO_STYLE_ITALIC,
                                               nullptr);
}

void LogViewer::appendLog(const std::string& message, bool is_error) {
    pruneLinesIfNeeded();

    // Get current time with microseconds
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(
        now.time_since_epoch()) % 1000000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(6) << microseconds.count() << " ";
    std::string timestamp = ss.str();

    // Append to buffer
    GtkTextIter end_iter;
    gtk_text_buffer_get_end_iter(text_buffer_, &end_iter);

    // Add timestamp
    gtk_text_buffer_insert_with_tags(text_buffer_, &end_iter,
                                    timestamp.c_str(), -1,
                                    timestamp_tag_, nullptr);

    // Add message
    gtk_text_buffer_insert_with_tags(text_buffer_, &end_iter,
                                    message.c_str(), -1,
                                    is_error ? error_tag_ : info_tag_, nullptr);

    // Add newline
    gtk_text_buffer_insert(text_buffer_, &end_iter, "\n", 1);

    line_count_++;

    if (auto_scroll_) {
        scrollToBottom();
    }
}

void LogViewer::clear() {
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(text_buffer_, &start, &end);
    gtk_text_buffer_delete(text_buffer_, &start, &end);
    line_count_ = 0;
}

void LogViewer::scrollToBottom() {
    GtkTextIter end_iter;
    gtk_text_buffer_get_end_iter(text_buffer_, &end_iter);
    gtk_text_view_scroll_to_iter(text_view_, &end_iter, 0.0, FALSE, 0.0, 1.0);
}

void LogViewer::onClearClicked() {
    clear();
}

void LogViewer::pruneLinesIfNeeded() {
    if (line_count_ >= MAX_LINES) {
        GtkTextIter start, end;
        gtk_text_buffer_get_start_iter(text_buffer_, &start);
        end = start;

        // Move to line 100 to delete old entries
        for (int i = 0; i < 100; ++i) {
            gtk_text_iter_forward_line(&end);
        }

        gtk_text_buffer_delete(text_buffer_, &start, &end);
        line_count_ -= 100;
    }
}
