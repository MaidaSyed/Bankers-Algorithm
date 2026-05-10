/*
 * gui/request_form.h - Resource request input form
 */

#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <vector>
#include "types.h"
#include <gtk/gtk.h>

/**
 * @class RequestForm
 * @brief Input form for submitting resource requests
 *
 * Features:
 * - Process ID spinbutton
 * - Resource vector entry fields
 * - Submit and clear buttons
 * - Input validation
 * - Real-time syntax checking
 */
class RequestForm {
public:
    /**
     * @brief Request callback function type
     * Parameters: (process_id, resource_vector)
     */
    using RequestCallback = std::function<void(int, const std::vector<int>&)>;

    /**
     * @brief Constructor
     * @param num_processes Number of processes in system
     * @param num_resources Number of resources in system
     */
    RequestForm(int num_processes, int num_resources);

    /**
     * @brief Destructor
     */
    ~RequestForm();

    /**
     * @brief Get the main container widget
     * @return GtkWidget pointer
     */
    GtkWidget* getWidget() const { return container_; }

    /**
     * @brief Set callback for request submission
     * @param callback Function to call when request is submitted
     */
    void setRequestCallback(const RequestCallback& callback) {
        request_callback_ = callback;
    }

    /**
     * @brief Clear form fields
     */
    void clear();

    /**
     * @brief Enable/disable form
     * @param enabled true to enable, false to disable
     */
    void setEnabled(bool enabled);

private:
    GtkWidget* container_;
    GtkSpinButton* process_id_spin_;
    std::vector<GtkEntry*> resource_entries_;
    GtkButton* submit_button_;
    GtkButton* clear_button_;
    GtkLabel* validation_label_;

    int num_processes_;
    int num_resources_;

    RequestCallback request_callback_;

    void buildUI();
    bool validateInputs() const;
    std::optional<std::vector<int>> getRequestVector() const;
    void onSubmitClicked();
    void onClearClicked();
};
