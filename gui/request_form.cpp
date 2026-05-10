/*
 * gui/request_form.cpp - Request form implementation
 */

#include "request_form.h"
#include "logger.h"
#include <sstream>

RequestForm::RequestForm(int num_processes, int num_resources)
    : num_processes_(num_processes), num_resources_(num_resources),
      container_(nullptr), process_id_spin_(nullptr),
      submit_button_(nullptr), clear_button_(nullptr),
      validation_label_(nullptr) {

    container_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(container_), 15);

    buildUI();
}

RequestForm::~RequestForm() {
    // GTK cleans up
}

void RequestForm::buildUI() {
    // Title
    GtkLabel* title = GTK_LABEL(gtk_label_new("Request Resource"));
    PangoAttrList* attr = pango_attr_list_new();
    PangoAttribute* font_attr = pango_attr_font_desc_new(
        pango_font_description_from_string("Sans 14 Bold"));
    pango_attr_list_insert(attr, font_attr);
    gtk_label_set_attributes(title, attr);
    pango_attr_list_unref(attr);
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(title), FALSE, FALSE, 0);

    // Process ID selector
    GtkBox* pid_box = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10));
    GtkLabel* pid_label = GTK_LABEL(gtk_label_new("Process ID:"));
    gtk_box_pack_start(pid_box, GTK_WIDGET(pid_label), FALSE, FALSE, 0);

    process_id_spin_ = GTK_SPIN_BUTTON(
        gtk_spin_button_new_with_range(0, num_processes_ - 1, 1));
    gtk_box_pack_start(pid_box, GTK_WIDGET(process_id_spin_), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(pid_box), FALSE, FALSE, 0);

    // Resource request fields
    GtkLabel* resources_label = GTK_LABEL(gtk_label_new("Resource Request:"));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(resources_label), FALSE, FALSE, 0);

    for (int i = 0; i < num_resources_; ++i) {
        GtkBox* res_box = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5));

        std::string label_text = "R" + std::to_string(i) + ":";
        GtkLabel* res_label = GTK_LABEL(gtk_label_new(label_text.c_str()));
        gtk_box_pack_start(res_box, GTK_WIDGET(res_label), FALSE, FALSE, 0);

        GtkEntry* entry = GTK_ENTRY(gtk_entry_new());
        gtk_entry_set_text(entry, "0");
        resource_entries_.push_back(entry);
        gtk_box_pack_start(res_box, GTK_WIDGET(entry), TRUE, TRUE, 0);

        gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(res_box), FALSE, FALSE, 0);
    }

    // Validation label
    validation_label_ = GTK_LABEL(gtk_label_new(""));
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(validation_label_),
                      FALSE, FALSE, 0);

    // Buttons
    GtkBox* button_box = GTK_BOX(gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10));

    submit_button_ = GTK_BUTTON(gtk_button_new_with_label("Submit Request"));
    g_signal_connect(submit_button_, "clicked",
                    G_CALLBACK(+[](GtkButton* btn, gpointer data) {
                        auto* form = static_cast<RequestForm*>(data);
                        form->onSubmitClicked();
                    }), this);
    gtk_box_pack_start(button_box, GTK_WIDGET(submit_button_), TRUE, TRUE, 0);

    clear_button_ = GTK_BUTTON(gtk_button_new_with_label("Clear"));
    g_signal_connect(clear_button_, "clicked",
                    G_CALLBACK(+[](GtkButton* btn, gpointer data) {
                        auto* form = static_cast<RequestForm*>(data);
                        form->onClearClicked();
                    }), this);
    gtk_box_pack_start(button_box, GTK_WIDGET(clear_button_), TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(button_box), FALSE, FALSE, 0);

    gtk_widget_show_all(container_);
}

void RequestForm::clear() {
    gtk_spin_button_set_value(process_id_spin_, 0);
    for (auto entry : resource_entries_) {
        gtk_entry_set_text(entry, "0");
    }
    gtk_label_set_text(validation_label_, "");
}

void RequestForm::setEnabled(bool enabled) {
    gtk_widget_set_sensitive(GTK_WIDGET(process_id_spin_), enabled);
    for (auto entry : resource_entries_) {
        gtk_widget_set_sensitive(GTK_WIDGET(entry), enabled);
    }
    gtk_widget_set_sensitive(GTK_WIDGET(submit_button_), enabled);
    gtk_widget_set_sensitive(GTK_WIDGET(clear_button_), enabled);
}

bool RequestForm::validateInputs() const {
    for (auto entry : resource_entries_) {
        const char* text = gtk_entry_get_text(entry);
        if (!text || text[0] == '\0') return false;
        try {
            int val = std::stoi(text);
            if (val < 0) return false;
        } catch (...) {
            return false;
        }
    }
    return true;
}

std::optional<std::vector<int>> RequestForm::getRequestVector() const {
    if (!validateInputs()) {
        return std::nullopt;
    }

    ResourceVector vec;
    for (auto entry : resource_entries_) {
        const char* text = gtk_entry_get_text(entry);
        vec.push_back(std::stoi(text));
    }
    return vec;
}

void RequestForm::onSubmitClicked() {
    if (!validateInputs()) {
        gtk_label_set_text(validation_label_, "Invalid input: All values must be non-negative integers");
        return;
    }

    auto req_vec = getRequestVector();
    if (!req_vec.has_value()) {
        gtk_label_set_text(validation_label_, "Error reading request vector");
        return;
    }

    int pid = gtk_spin_button_get_value_as_int(process_id_spin_);

    if (request_callback_) {
        request_callback_(pid, req_vec.value());
        clear();
    }
}

void RequestForm::onClearClicked() {
    clear();
}
