#ifndef INTEGRATION_VIS_H
#define INTEGRATION_VIS_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gsl/gsl_math.h>
#include <cairo/cairo.h>

// Grid dimensions
typedef struct {
    int width;
    int height;
    double xmin;
    double xmax;
    double ymin;
    double ymax;
} GridDimensions;

// Function pointer type for mathematical functions
typedef double (*MathFunction)(double x, void *params);

// Cell structure for grid
typedef struct {
    int is_filled;  // 0 = empty, 1 = partial, 2 = full
    double value;   // For partial fills, stores percentage filled
} Cell;

// Grid structure
typedef struct {
    int width;
    int height;
    Cell **cells;
    double cell_size;
} Grid;

// Function prototypes
Grid* create_grid(int width, int height);
void free_grid(Grid *grid);
void calculate_integral(Grid *grid, MathFunction f, void *params, 
                         double xmin, double xmax, double ymin, double ymax);
void subdivide_cell(Grid *grid, int x, int y, int level, int max_level,
                    MathFunction f, void *params, 
                    double x1, double y1, double x2, double y2);
double compute_integral_value(Grid *grid, double cell_area);
void render_grid_to_png(Grid *grid, const char *filename, 
                       MathFunction f, void *params,
                       double xmin, double xmax, double ymin, double ymax);

#endif
