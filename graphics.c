#include <stdio.h>
#include <stdlib.h>
#include "graphics.h"

// Initialize the canvas with '_' (underscore) characters
void init_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = '_';
        }
    }
}

// Line drawing using Bresenham's algorithm
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1);
    int sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    int e2;

    while (1) {
        if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
            canvas[y1][x1] = '*';
        }
        if (x1 == x2 && y1 == y2) {
            break;
        }
        e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Rectangle drawing (outline using asterisks)
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    
    // Draw top and bottom sides
    for (int i = 0; i < w; i++) {
        int tx = x + i;
        if (tx >= 0 && tx < WIDTH) {
            if (y >= 0 && y < HEIGHT) canvas[y][tx] = '*';
            if (y + h - 1 >= 0 && y + h - 1 < HEIGHT) canvas[y + h - 1][tx] = '*';
        }
    }
    // Draw left and right sides
    for (int i = 0; i < h; i++) {
        int ty = y + i;
        if (ty >= 0 && ty < HEIGHT) {
            if (x >= 0 && x < WIDTH) canvas[ty][x] = '*';
            if (x + w - 1 >= 0 && x + w - 1 < WIDTH) canvas[ty][x + w - 1] = '*';
        }
    }
}

// Plot points in all 8 octants for a circle
static void plot_circle_points(char canvas[HEIGHT][WIDTH], int cx, int cy, int x, int y) {
    int points[8][2] = {
        {cx + x, cy + y}, {cx - x, cy + y}, {cx + x, cy - y}, {cx - x, cy - y},
        {cx + y, cy + x}, {cx - y, cy + x}, {cx + y, cy - x}, {cx - y, cy - x}
    };
    for (int i = 0; i < 8; i++) {
        int px = points[i][0];
        int py = points[i][1];
        if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
            canvas[py][px] = '*';
        }
    }
}

// Circle drawing using Midpoint Circle algorithm
void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int r) {
    if (r < 0) return;
    if (r == 0) {
        if (cx >= 0 && cx < WIDTH && cy >= 0 && cy < HEIGHT) {
            canvas[cy][cx] = '*';
        }
        return;
    }
    
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;
    plot_circle_points(canvas, cx, cy, x, y);
    
    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        plot_circle_points(canvas, cx, cy, x, y);
    }
}

// Triangle drawing (connects three vertices)
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(canvas, x1, y1, x2, y2);
    draw_line(canvas, x2, y2, x3, y3);
    draw_line(canvas, x3, y3, x1, y1);
}

// Display the canvas wrapped in a coordinate grid frame
void display_canvas(const char canvas[HEIGHT][WIDTH]) {
    // Print column header (tens digit)
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        if (x % 10 == 0) {
            printf("%d", (x / 10) % 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Print column header (units digit)
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        printf("%d", x % 10);
    }
    printf("\n");

    // Print top border
    printf("   +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n");

    // Print rows with row indices
    for (int y = 0; y < HEIGHT; y++) {
        printf("%02d |", y);
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x] == '*') {
                // Bright Green for objects to make the design look premium
                printf("\033[1;32m*\033[0m");
            } else {
                printf("%c", canvas[y][x]);
            }
        }
        printf("|\n");
    }

    // Print bottom border
    printf("   +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n");
}
