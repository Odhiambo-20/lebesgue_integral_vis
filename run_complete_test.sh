#!/bin/bash

echo "===== Running complete test of the Lebesgue Integral Visualization Tool ====="

# Clean previous build
make clean

# Build the project
make

# Run with default settings
echo "Running with default settings..."
./bin/lebesgue_integral_vis

# Run with modified parameters for different functions
echo "Adding more test cases in main.c..."

cat > src/test_main.c << 'EOT'
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gsl/gsl_math.h>
#include <gsl/gsl_integration.h>
#include "../include/integration_vis.h"

// Example functions to integrate
double square_function(double x, void *params) {
    return x*x;
}

double sine_function(double x, void *params) {
    return sin(x) + 0.5;
}

double gaussian_function(double x, void *params) {
    return exp(-pow(x-5, 2)/2.0);
}

double two_peak_function(double x, void *params) {
    return exp(-pow(x-2, 2)) + 0.5*exp(-pow(x-6, 2)/0.5);
}

void test_function(const char* name, MathFunction f, double xmin, double xmax, 
                  double ymin, double ymax, int grid_width, int grid_height) {
    printf("\n===== Testing %s function =====\n", name);
    
    // Create a unique filename
    char filename[100];
    sprintf(filename, "output/lebesgue_%s.png", name);
    
    // Create grid
    Grid *grid = create_grid(grid_width, grid_height);
    
    // Calculate integral using our grid method
    calculate_integral(grid, f, NULL, xmin, xmax, ymin, ymax);
    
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
    F.function = f;
    F.params = NULL;

    gsl_integration_qags(&F, xmin, xmax, 0, 1e-7, 1000, workspace, &result, &error);
    gsl_integration_workspace_free(workspace);
    
    printf("GSL computed integral value: %.6f\n", result);
    printf("Absolute error compared to GSL: %.6f\n", fabs(result - integral_value));
    printf("Relative error: %.2f%%\n", 100.0 * fabs(result - integral_value) / result);
    
    // Render grid visualization
    render_grid_to_png(grid, filename, f, NULL, xmin, xmax, ymin, ymax);
    printf("Visualization saved to %s\n", filename);
    
    // Cleanup
    free_grid(grid);
}

int main(int argc, char *argv[]) {
    // Test various functions
    test_function("square", square_function, 0.0, 4.0, 0.0, 16.0, 80, 80);
    test_function("sine", sine_function, 0.0, 2*M_PI, 0.0, 1.5, 100, 50);
    test_function("gaussian", gaussian_function, 0.0, 10.0, 0.0, 1.0, 100, 50);
    test_function("two_peak", two_peak_function, 0.0, 8.0, 0.0, 1.5, 100, 50);
    
    printf("\nAll tests completed successfully!\n");
    return 0;
}
EOT

# Compile and run the test version
gcc -Wall -Wextra -O2 -I./include src/grid.c src/integration.c src/render.c src/test_main.c -o bin/lebesgue_test -lm -lgsl -lgslcblas -lcairo
./bin/lebesgue_test

echo "===== Test completed! ====="
echo "You can find all visualizations in the output directory"
