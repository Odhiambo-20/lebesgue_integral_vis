#include "../include/integration_vis.h"

void render_grid_to_png(Grid *grid, const char *filename, 
                       MathFunction f, void *params,
                       double xmin, double xmax, double ymin, double ymax) {
    const int cell_pixel_size = 8;
    int width = grid->width * cell_pixel_size;
    int height = grid->height * cell_pixel_size;
    int border = 50;
    
    // Create Cairo surface and context
    cairo_surface_t *surface = cairo_image_surface_create(
        CAIRO_FORMAT_ARGB32, width + 2 * border, height + 2 * border);
    cairo_t *cr = cairo_create(surface);
    
    // Fill background
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
    
    // Draw grid
    cairo_set_line_width(cr, 0.5);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.2);
    
    for (int i = 0; i <= grid->width; i++) {
        cairo_move_to(cr, border + i * cell_pixel_size, border);
        cairo_line_to(cr, border + i * cell_pixel_size, border + height);
        cairo_stroke(cr);
    }
    
    for (int i = 0; i <= grid->height; i++) {
        cairo_move_to(cr, border, border + i * cell_pixel_size);
        cairo_line_to(cr, border + width, border + i * cell_pixel_size);
        cairo_stroke(cr);
    }
    
    // Draw grid points
    cairo_set_source_rgb(cr, 0, 0, 0);
    double point_radius = 1.0;
    
    for (int y = 0; y <= grid->height; y++) {
        for (int x = 0; x <= grid->width; x++) {
            cairo_arc(cr, border + x * cell_pixel_size, 
                     border + height - y * cell_pixel_size, 
                     point_radius, 0, 2 * M_PI);
            cairo_fill(cr);
        }
    }
    
    // Draw filled cells
    for (int y = 0; y < grid->height; y++) {
        for (int x = 0; x < grid->width; x++) {
            Cell cell = grid->cells[y][x];
            
            if (cell.is_filled > 0) {
                // Use different shades of red based on y-value
                double normalized_y = (double)(grid->height - y) / grid->height;
                double r = 1.0;
                double g = 0.2 * (1.0 - normalized_y);
                double b = 0.5 * (1.0 - normalized_y);
                double a = cell.value;
                
                if (cell.is_filled == 2) {
                    a = 1.0;  // Fully filled
                }
                
                cairo_set_source_rgba(cr, r, g, b, a);
                cairo_rectangle(cr, 
                               border + x * cell_pixel_size, 
                               border + height - (y + 1) * cell_pixel_size, 
                               cell_pixel_size, cell_pixel_size);
                cairo_fill(cr);
            }
        }
    }
    
    // Draw function curve
    cairo_set_line_width(cr, 2.0);
    cairo_set_source_rgb(cr, 0, 0, 0);
    
    int points = width;
    double dx = (xmax - xmin) / points;
    
    cairo_move_to(cr, border, border + height - (f(xmin, params) - ymin) * height / (ymax - ymin));
    
    for (int i = 1; i <= points; i++) {
        double x = xmin + i * dx;
        double y = f(x, params);
        double px = border + i * width / points;
        double py = border + height - (y - ymin) * height / (ymax - ymin);
        cairo_line_to(cr, px, py);
    }
    
    cairo_stroke(cr);
    
    // Draw axes
    cairo_set_line_width(cr, 1.0);
    cairo_set_source_rgb(cr, 0, 0, 0);
    
    // X-axis
    if (ymin <= 0 && ymax >= 0) {
        double y0 = border + height - (0 - ymin) * height / (ymax - ymin);
        cairo_move_to(cr, border, y0);
        cairo_line_to(cr, border + width, y0);
        cairo_stroke(cr);
        
        // X-axis arrow
        cairo_move_to(cr, border + width, y0);
        cairo_line_to(cr, border + width - 10, y0 - 5);
        cairo_line_to(cr, border + width - 10, y0 + 5);
        cairo_close_path(cr);
        cairo_fill(cr);
    }
    
    // Y-axis
    if (xmin <= 0 && xmax >= 0) {
        double x0 = border + (0 - xmin) * width / (xmax - xmin);
        cairo_move_to(cr, x0, border + height);
        cairo_line_to(cr, x0, border);
        cairo_stroke(cr);
        
        // Y-axis arrow
        cairo_move_to(cr, x0, border);
        cairo_line_to(cr, x0 - 5, border + 10);
        cairo_line_to(cr, x0 + 5, border + 10);
        cairo_close_path(cr);
        cairo_fill(cr);
    }
    
    // Save the image
    cairo_surface_write_to_png(surface, filename);
    
    // Cleanup
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}
