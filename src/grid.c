#include "../include/integration_vis.h"

Grid* create_grid(int width, int height) {
    Grid *grid = (Grid*)malloc(sizeof(Grid));
    if (!grid) {
        fprintf(stderr, "Failed to allocate memory for grid\n");
        exit(EXIT_FAILURE);
    }
    
    grid->width = width;
    grid->height = height;
    grid->cell_size = 1.0;
    
    // Allocate memory for cells
    grid->cells = (Cell**)malloc(height * sizeof(Cell*));
    if (!grid->cells) {
        fprintf(stderr, "Failed to allocate memory for grid cells\n");
        free(grid);
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < height; i++) {
        grid->cells[i] = (Cell*)calloc(width, sizeof(Cell));
        if (!grid->cells[i]) {
            fprintf(stderr, "Failed to allocate memory for grid row %d\n", i);
            for (int j = 0; j < i; j++) {
                free(grid->cells[j]);
            }
            free(grid->cells);
            free(grid);
            exit(EXIT_FAILURE);
        }
    }
    
    return grid;
}

void free_grid(Grid *grid) {
    if (grid) {
        if (grid->cells) {
            for (int i = 0; i < grid->height; i++) {
                free(grid->cells[i]);
            }
            free(grid->cells);
        }
        free(grid);
    }
}
