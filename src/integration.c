#include "../include/integration_vis.h"

// Check if point is inside function (y <= f(x))
static int is_point_inside(double x, double y, MathFunction f, void *params) {
    return y <= f(x, params);
}

// Calculate how much of a cell is filled by sampling multiple points
static double calculate_cell_fill(double x1, double y1, double x2, double y2, 
                                 MathFunction f, void *params) {
    const int samples = 10; // Number of sample points per dimension
    int inside_points = 0;
    
    double dx = (x2 - x1) / samples;
    double dy = (y2 - y1) / samples;
    
    for (int i = 0; i < samples; i++) {
        double x = x1 + (i + 0.5) * dx;
        for (int j = 0; j < samples; j++) {
            double y = y1 + (j + 0.5) * dy;
            if (is_point_inside(x, y, f, params)) {
                inside_points++;
            }
        }
    }
    
    return (double)inside_points / (samples * samples);
}

void subdivide_cell(Grid *grid, int x, int y, int level, int max_level,
                   MathFunction f, void *params, 
                   double x1, double y1, double x2, double y2) {
    // Check corners
    int tl = is_point_inside(x1, y2, f, params);
    int tr = is_point_inside(x2, y2, f, params);
    int bl = is_point_inside(x1, y1, f, params);
    int br = is_point_inside(x2, y1, f, params);
    
    int corner_sum = tl + tr + bl + br;
    
    // If all corners are inside or outside, cell is fully filled or empty
    if (corner_sum == 4) {
        grid->cells[y][x].is_filled = 2; // Fully filled
        grid->cells[y][x].value = 1.0;
        return;
    } else if (corner_sum == 0) {
        // Check a few more points to make sure we're not missing the function
        double center_fill = calculate_cell_fill(x1, y1, x2, y2, f, params);
        if (center_fill < 0.01) {
            grid->cells[y][x].is_filled = 0; // Empty
            grid->cells[y][x].value = 0.0;
            return;
        }
    }
    
    // If we've reached max recursion level, calculate approximate fill
    if (level >= max_level) {
        double fill = calculate_cell_fill(x1, y1, x2, y2, f, params);
        grid->cells[y][x].is_filled = 1; // Partially filled
        grid->cells[y][x].value = fill;
        return;
    }
    
    // Otherwise, recursively subdivide into higher resolution
    // For visualization purposes, we keep the grid size the same
    // but store the subdivision results as partial fills
    double xmid = (x1 + x2) / 2;
    double ymid = (y1 + y2) / 2;
    
    // Calculate fill by recursively checking subdivisions
    double fill = 0.0;
    
    // Bottom-left quadrant
    double bl_fill = calculate_cell_fill(x1, y1, xmid, ymid, f, params);
    fill += bl_fill * 0.25;
    
    // Bottom-right quadrant
    double br_fill = calculate_cell_fill(xmid, y1, x2, ymid, f, params);
    fill += br_fill * 0.25;
    
    // Top-left quadrant
    double tl_fill = calculate_cell_fill(x1, ymid, xmid, y2, f, params);
    fill += tl_fill * 0.25;
    
    // Top-right quadrant
    double tr_fill = calculate_cell_fill(xmid, ymid, x2, y2, f, params);
    fill += tr_fill * 0.25;
    
    grid->cells[y][x].is_filled = 1; // Partially filled
    grid->cells[y][x].value = fill;
}

void calculate_integral(Grid *grid, MathFunction f, void *params, 
                        double xmin, double xmax, double ymin, double ymax) {
    double dx = (xmax - xmin) / grid->width;
    double dy = (ymax - ymin) / grid->height;
    grid->cell_size = dx; // Assuming square cells (dx=dy)
    
    for (int y = 0; y < grid->height; y++) {
        for (int x = 0; x < grid->width; x++) {
            double x1 = xmin + x * dx;
            double y1 = ymin + y * dy;
            double x2 = x1 + dx;
            double y2 = y1 + dy;
            
            subdivide_cell(grid, x, y, 0, 3, f, params, x1, y1, x2, y2);
        }
    }
}

double compute_integral_value(Grid *grid, double cell_area) {
    double sum = 0.0;
    
    for (int y = 0; y < grid->height; y++) {
        for (int x = 0; x < grid->width; x++) {
            Cell cell = grid->cells[y][x];
            if (cell.is_filled == 2) {
                // Fully filled cell
                sum += cell_area;
            } else if (cell.is_filled == 1) {
                // Partially filled cell
                sum += cell_area * cell.value;
            }
        }
    }
    
    return sum;
}
