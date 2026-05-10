/*
 * gui/matrix_display.h - Resource allocation matrices display panel
 */

#pragma once

#include <memory>
#include <string>
#include <vector>
#include "types.h"
#include <gtk/gtk.h>

/**
 * @class MatrixDisplay
 * @brief Displays Allocation, Maximum, Need, and Available matrices
 *
 * Uses GtkTreeView with color-coded cells for visual clarity
 * Updates dynamically when system state changes
 */
class MatrixDisplay {
public:
    /**
     * @brief Constructor
     * @param num_processes Number of processes
     * @param num_resources Number of resources
     */
    MatrixDisplay(int num_processes, int num_resources);

    /**
     * @brief Destructor
     */
    ~MatrixDisplay();

    /**
     * @brief Get the main container widget
     * @return GtkWidget pointer
     */
    GtkWidget* getWidget() const { return container_; }

    /**
     * @brief Update display with new system state
     * @param allocation Resource allocation matrix
     * @param maximum Maximum resource matrix
     * @param need Need matrix
     * @param available Available resources
     */
    void updateState(const std::vector<std::vector<int>>& allocation,
                    const std::vector<std::vector<int>>& maximum,
                    const std::vector<std::vector<int>>& need,
                    const std::vector<int>& available);

    /**
     * @brief Clear all data
     */
    void clear();

private:
    GtkWidget* container_;
    GtkNotebook* notebook_;  // Tabs for different matrices

    int num_processes_;
    int num_resources_;

    // TreeView models for each matrix
    GtkListStore* allocation_store_;
    GtkListStore* maximum_store_;
    GtkListStore* need_store_;
    GtkListStore* available_store_;

    // TreeViews for each matrix
    GtkTreeView* allocation_view_;
    GtkTreeView* maximum_view_;
    GtkTreeView* need_view_;
    GtkTreeView* available_view_;

    void buildUI();
    GtkWidget* createMatrixView(GtkListStore* store, const std::string& name);
    void updateMatrixView(GtkListStore* store, const std::vector<std::vector<int>>& matrix);
    void updateAvailableView(GtkListStore* store, const std::vector<int>& available);
};
