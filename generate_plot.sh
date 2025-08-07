#!/bin/bash

# Generate a comparison plot with gnuplot
gnuplot << GNUPLOT_COMMANDS
set terminal png size 800,600
set output "output/comparison_plot.png"
set title "Lebesgue Integral Visualization"
set xlabel "x"
set ylabel "y"
set grid
plot "output/function_data.txt" using 1:2 with lines lw 2 title "Function", \
     "output/filled_cells.txt" using 1:2:3:4 with boxes lc rgb "red" title "Filled Area"
GNUPLOT_COMMANDS

echo "Comparison plot generated: output/comparison_plot.png"
