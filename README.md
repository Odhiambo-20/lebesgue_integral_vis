# Lebesgue Integral Visualization Tool

This tool visualizes numerical integration using a grid-based subdivision method, similar to Lebesgue integration. The visualization shows how the integral fills up the space under a function with colored grid cells.

## Features

- Grid-based numerical integration visualization
- Recursive subdivision for increased precision
- Comparison with GSL (GNU Scientific Library) integration results
- Cairo-based rendering of the visualization with function curve overlay

## Requirements

- GSL (GNU Scientific Library)
- Cairo graphics library
- GNU Make
- GCC compiler

## Building and Running

1. Make sure you have all prerequisites installed
2. Run `make` to build the program
3. Run `make run` to execute and generate visualization
4. The output image will be in the `output` directory

## Example Output

The tool generates a visualization showing:
- The function curve in black
- Grid of points showing the subdivision
- Red/pink colored cells representing the area under the curve
- Different shades indicate vertical position (darker = lower)

## Integration Methods

This program implements a grid-based approach to numerical integration where:
1. The region is divided into a grid of square cells
2. Each cell is recursively subdivided for better precision
3. Cells are classified as fully filled, partially filled, or empty
4. The integral is computed by summing the contributions of all cells

## License

This software is provided under the GNU General Public License v3.0.
