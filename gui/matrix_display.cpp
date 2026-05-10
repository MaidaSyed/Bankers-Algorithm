/*
 * gui/matrix_display.cpp - Matrix display implementation
 */

#include "matrix_display.h"
#include "utils.h"
#include <sstream>

MatrixDisplay::MatrixDisplay(int num_processes, int num_resources)
    : num_processes_(num_processes), num_resources_(num_resources),
      allocation_store_(nullptr), maximum_store_(nullptr),
      need_store_(nullptr), available_store_(nullptr),
      allocation_view_(nullptr), maximum_view_(nullptr),
      need_view_(nullptr), available_view_(nullptr) {

    container_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(container_), 10);

    notebook_ = GTK_NOTEBOOK(gtk_notebook_new());
    gtk_box_pack_start(GTK_BOX(container_), GTK_WIDGET(notebook_), TRUE, TRUE, 0);

    buildUI();
}

MatrixDisplay::~MatrixDisplay() {
    // Cleanup is handled by GTK
}

void MatrixDisplay::buildUI() {
    // Create tabs for each matrix
    GtkWidget* label;

    // Allocation tab - build store dynamically
    std::vector<GType> types;
    types.push_back(G_TYPE_STRING);  // Process label column
    for (int i = 0; i < num_resources_; ++i) types.push_back(G_TYPE_INT);
    
    allocation_store_ = gtk_list_store_newv(types.size(), types.data());
    allocation_view_ = GTK_TREE_VIEW(gtk_tree_view_new());
    GtkWidget* allocation_scrolled = createMatrixView(allocation_store_, "Allocation");
    label = gtk_label_new("Allocation");
    gtk_notebook_append_page(notebook_, allocation_scrolled, label);

    // Maximum tab
    maximum_store_ = gtk_list_store_newv(types.size(), types.data());
    maximum_view_ = GTK_TREE_VIEW(gtk_tree_view_new());
    GtkWidget* maximum_scrolled = createMatrixView(maximum_store_, "Maximum");
    label = gtk_label_new("Maximum");
    gtk_notebook_append_page(notebook_, maximum_scrolled, label);

    // Need tab
    need_store_ = gtk_list_store_newv(types.size(), types.data());
    need_view_ = GTK_TREE_VIEW(gtk_tree_view_new());
    GtkWidget* need_scrolled = createMatrixView(need_store_, "Need");
    label = gtk_label_new("Need");
    gtk_notebook_append_page(notebook_, need_scrolled, label);

    // Available tab
    available_store_ = gtk_list_store_newv(types.size(), types.data());
    available_view_ = GTK_TREE_VIEW(gtk_tree_view_new());
    GtkWidget* available_scrolled = createMatrixView(available_store_, "Available");
    label = gtk_label_new("Available");
    gtk_notebook_append_page(notebook_, available_scrolled, label);

    gtk_widget_show_all(container_);
}

GtkWidget* MatrixDisplay::createMatrixView(GtkListStore* store,
                                          const std::string& name) {
    GtkWidget* scrolled = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC,
                                   GTK_POLICY_AUTOMATIC);

    GtkTreeView* view = GTK_TREE_VIEW(gtk_tree_view_new());

    // Set the model (store) on the view
    gtk_tree_view_set_model(view, GTK_TREE_MODEL(store));

    // Add columns
    for (int i = 0; i < num_resources_ + 1; ++i) {
        GtkCellRenderer* renderer = gtk_cell_renderer_text_new();
        GtkTreeViewColumn* column;

        if (i == 0) {
            column = gtk_tree_view_column_new_with_attributes(
                "Process", renderer, "text", 0, nullptr);
        } else {
            std::string res_name = "R" + std::to_string(i - 1);
            column = gtk_tree_view_column_new_with_attributes(
                res_name.c_str(), renderer, "text", i, nullptr);
        }

        gtk_tree_view_append_column(view, column);
    }

    gtk_container_add(GTK_CONTAINER(scrolled), GTK_WIDGET(view));
    return scrolled;
}

void MatrixDisplay::updateState(const std::vector<std::vector<int>>& allocation,
                                  const std::vector<std::vector<int>>& maximum,
                                  const std::vector<std::vector<int>>& need,
                                  const std::vector<int>& available) {
    updateMatrixView(allocation_store_, allocation);
    updateMatrixView(maximum_store_, maximum);
    updateMatrixView(need_store_, need);
    updateAvailableView(available_store_, available);
}

void MatrixDisplay::updateMatrixView(GtkListStore* store,
                                     const std::vector<std::vector<int>>& matrix) {
    gtk_list_store_clear(store);

    for (size_t i = 0; i < matrix.size(); ++i) {
        GtkTreeIter iter;
        gtk_list_store_append(store, &iter);

        // Set process label
        std::string proc_name = "P" + std::to_string(i);
        gtk_list_store_set(store, &iter, 0, proc_name.c_str(), -1);

        // Set resource values
        for (size_t j = 0; j < matrix[i].size(); ++j) {
            gtk_list_store_set(store, &iter, j + 1, matrix[i][j], -1);
        }
    }
}

void MatrixDisplay::updateAvailableView(GtkListStore* store,
                                        const std::vector<int>& available) {
    gtk_list_store_clear(store);

    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Available", -1);

    for (size_t j = 0; j < available.size(); ++j) {
        gtk_list_store_set(store, &iter, j + 1, available[j], -1);
    }
}

void MatrixDisplay::clear() {
    gtk_list_store_clear(allocation_store_);
    gtk_list_store_clear(maximum_store_);
    gtk_list_store_clear(need_store_);
    gtk_list_store_clear(available_store_);
}
