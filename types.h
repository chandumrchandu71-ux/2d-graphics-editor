#ifndef TYPES_H
#define TYPES_H

#define WIDTH 80
#define HEIGHT 25
#define MAX_SHAPES 100

// Enum representing the supported shape types
typedef enum {
    SHAPE_LINE = 1,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

// Parameters for a Line: from (x1, y1) to (x2, y2)
typedef struct {
    int x1, y1;
    int x2, y2;
} LineParams;

// Parameters for a Rectangle: top-left (x, y) and dimensions
typedef struct {
    int x, y;
    int width, height;
} RectParams;

// Parameters for a Circle: center (cx, cy) and radius
typedef struct {
    int cx, cy;
    int radius;
} CircleParams;

// Parameters for a Triangle: vertices (x1, y1), (x2, y2), and (x3, y3)
typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} TriangleParams;

// Unified Shape structure
typedef struct {
    int id; // Unique identifier for modifying and deleting
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriangleParams triangle;
    } params;
} Shape;

#endif // TYPES_H
