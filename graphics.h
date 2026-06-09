#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "types.h"

// Initialize the 2D array canvas with the character '_'
void init_canvas(char canvas[HEIGHT][WIDTH]);

// Line drawing using Bresenham's algorithm
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2);

// Rectangle drawing (outline using asterisks)
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h);

// Circle drawing using Midpoint Circle algorithm
void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int r);

// Triangle drawing (connects three vertices)
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3);

// Display the canvas wrapped in a coordinate grid frame
void display_canvas(const char canvas[HEIGHT][WIDTH]);

#endif // GRAPHICS_H
