#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gsl/gsl_math.h>
#include <gsl/gsl_integration.h>
#include "../include/integration_vis.h"

// Example function to integrate: f(x) = sin(x) + 0.5
double example_function(double x, void *params) {
    return sin(x) + 0.5;
}

// Function with two peaks like in the Lebesgue example
double two_peak_function(double x, void *params) {
    return exp(-pow(x-2, 2)) + 0.5*exp(-pow(x-6, 2)/0.5);
}

int main(int argc, char *argv[]) {
    // Define integration bounds
    double xmin = 0.0;
    double xmax = 8.0;
    double ymin = 0.0;
    double ymax = 1.5;
    
    // Grid resolution
    int grid_width = 100;
    int grid_height = 50;
    
    // Create grid
    Grid *grid = create_grid(grid_width, grid_height);
    
    // Calculate integral using our grid method
    calculate_integral(grid, two_peak_function, NULL, xmin, xmax, ymin, ymax);
    
    // Compute cell area in the mathematical domain
    double dx = (xmax - xmin) / grid_width;
    double dy = (ymax - ymin) / grid_height;
    double cell_area = dx * dy;
    
    // Calculate integral value
    double integral_value = compute_integral_value(grid, cell_area);
    printf("Computed integral value using grid method: %.6f\n", integral_value);
    
    // Compare with GSL integration (for validation)
    gsl_integration_workspace *workspace = gsl_integration_workspace_alloc(1000);
    double result, error;
    gsl_function F;
    F.function = &two_peak_function;
    F.params = NULL;

    gsl_integration_qags(&F, xmin, xmax, 0, 1e-7, 1000, workspace, &result, &error);
    gsl_integration_workspace_free(workspace);
    
    printf("GSL computed integral value: %.6f\n", result);
    printf("Absolute error compared to GSL: %.6f\n", fabs(result - integral_value));
    
    // Render grid visualization
    render_grid_to_png(grid, "output/lebesgue_integral_visualization.png", 
                      two_peak_function, NULL, xmin, xmax, ymin, ymax);
    printf("Visualization saved to output/lebesgue_integral_visualization.png\n");
    
    // Cleanup
    free_grid(grid);
    
    return 0;
}
