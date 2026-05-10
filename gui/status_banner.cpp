/*
 * gui/status_banner.cpp - Status banner implementation
 */

#include "status_banner.h"
#include "utils.h"

StatusBanner::StatusBanner() : container_(nullptr), status_label_(nullptr),
                               sequence_label_(nullptr), stats_label_(nullptr) {
    container_ = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(container_), 15);

    buildUI();
}

StatusBanner::~StatusBanner() {
    // GTK cleans up
}

void StatusBanner::buildUI() {
    // Status label
    status_label_ = GTK_LABEL(gtk_label_new(""));
    PangoAttrList* attr = pango_attr_list_new();
    PangoAttribute* font = pango_attr_font_desc_new(
        pango_font_description_from_string("Sans 18 Bold"));
    pango_attr_list_insert(attr, font);
    gtk_label_set_attributes(status_label_, attr);
    pango_attr_list_unref(attr);
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(status_label_),
                      FALSE, FALSE, 0);

    // Separator
    GtkSeparator* sep = GTK_SEPARATOR(gtk_separator_new(GTK_ORIENTATION_VERTICAL));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(sep), FALSE, FALSE, 0);

    // Sequence label
    sequence_label_ = GTK_LABEL(gtk_label_new("Safe Sequence: —"));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(sequence_label_),
                      TRUE, TRUE, 0);

    // Executed sequence label (shows cumulative completed processes)
    executed_sequence_label_ = GTK_LABEL(gtk_label_new("Executed: —"));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(executed_sequence_label_),
                      TRUE, TRUE, 0);

    // Stats label
    stats_label_ = GTK_LABEL(gtk_label_new("Requests: 0 Granted | 0 Denied"));
    gtk_box_pack_end(GTK_BOX(container_), GTK_WIDGET(stats_label_),
                    FALSE, FALSE, 0);

    gtk_widget_show_all(container_);
    updateStatus(true, {});  // Initialize as safe
}

void StatusBanner::updateStatus(bool is_safe,
                                 const std::vector<int>& safe_sequence) {
    if (is_safe) {
        gtk_label_set_text(status_label_, "✓ SAFE");
    } else {
        gtk_label_set_text(status_label_, "✗ UNSAFE");
    }

    std::string seq_text = "Safe Sequence: ";
    if (!safe_sequence.empty()) {
        seq_text += utils::formatSequence(safe_sequence);
    } else {
        seq_text += "—";
    }
    gtk_label_set_text(sequence_label_, seq_text.c_str());

    applyStatusStyling(is_safe);
}

void StatusBanner::updateStatistics(int granted_count, int denied_count) {
    std::string stats = "Requests: " + std::to_string(granted_count) +
                       " Granted | " + std::to_string(denied_count) + " Denied";
    gtk_label_set_text(stats_label_, stats.c_str());
}

void StatusBanner::appendExecutedProcess(int process_id) {
    std::string current = gtk_label_get_text(executed_sequence_label_);
    std::string prefix = "Executed: ";

    std::string rest;
    if (current.rfind(prefix, 0) == 0) {
        rest = current.substr(prefix.size());
    } else {
        rest = current;
    }

    std::string pid_str = "P" + std::to_string(process_id);

    if (rest == "—" || rest.empty()) {
        gtk_label_set_text(executed_sequence_label_, (prefix + pid_str).c_str());
    } else {
        std::string updated = prefix + rest + " - " + pid_str;
        gtk_label_set_text(executed_sequence_label_, updated.c_str());
    }
}

void StatusBanner::clearExecutedSequence() {
    gtk_label_set_text(executed_sequence_label_, "Executed: —");
}

void StatusBanner::applyStatusStyling(bool is_safe) {
    GtkStyleContext* ctx = gtk_widget_get_style_context(GTK_WIDGET(status_label_));

    if (is_safe) {
        gtk_style_context_add_class(ctx, "safe-indicator");
        gtk_style_context_remove_class(ctx, "unsafe-indicator");
    } else {
        gtk_style_context_add_class(ctx, "unsafe-indicator");
        gtk_style_context_remove_class(ctx, "safe-indicator");
    }
}
