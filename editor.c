#include <stdio.h>
#include <stdlib.h>
#include "editor.h"
#include "graphics.h"

// Initialize editor state
void init_editor(EditorState *state) {
    state->count = 0;
    state->next_id = 1;
}

// Add a line shape
int add_line(EditorState *state, int x1, int y1, int x2, int y2) {
    if (state->count >= MAX_SHAPES) return 0;
    Shape *s = &state->shapes[state->count];
    s->id = state->next_id++;
    s->type = SHAPE_LINE;
    s->params.line.x1 = x1;
    s->params.line.y1 = y1;
    s->params.line.x2 = x2;
    s->params.line.y2 = y2;
    state->count++;
    return 1;
}

// Add a rectangle shape
int add_rectangle(EditorState *state, int x, int y, int w, int h) {
    if (state->count >= MAX_SHAPES) return 0;
    Shape *s = &state->shapes[state->count];
    s->id = state->next_id++;
    s->type = SHAPE_RECTANGLE;
    s->params.rect.x = x;
    s->params.rect.y = y;
    s->params.rect.width = w;
    s->params.rect.height = h;
    state->count++;
    return 1;
}

// Add a circle shape
int add_circle(EditorState *state, int cx, int cy, int r) {
    if (state->count >= MAX_SHAPES) return 0;
    Shape *s = &state->shapes[state->count];
    s->id = state->next_id++;
    s->type = SHAPE_CIRCLE;
    s->params.circle.cx = cx;
    s->params.circle.cy = cy;
    s->params.circle.radius = r;
    state->count++;
    return 1;
}

// Add a triangle shape
int add_triangle(EditorState *state, int x1, int y1, int x2, int y2, int x3, int y3) {
    if (state->count >= MAX_SHAPES) return 0;
    Shape *s = &state->shapes[state->count];
    s->id = state->next_id++;
    s->type = SHAPE_TRIANGLE;
    s->params.triangle.x1 = x1;
    s->params.triangle.y1 = y1;
    s->params.triangle.x2 = x2;
    s->params.triangle.y2 = y2;
    s->params.triangle.x3 = x3;
    s->params.triangle.y3 = y3;
    state->count++;
    return 1;
}

// Delete shape by user-friendly 1-based index
int delete_shape_by_index(EditorState *state, int index) {
    int idx = index - 1;
    if (idx < 0 || idx >= state->count) return 0;
    
    // Shift remaining shapes left
    for (int i = idx; i < state->count - 1; i++) {
        state->shapes[i] = state->shapes[i + 1];
    }
    state->count--;
    return 1;
}

// Get shape pointer by 1-based index (for editing)
Shape* get_shape_by_index(EditorState *state, int index) {
    int idx = index - 1;
    if (idx < 0 || idx >= state->count) return NULL;
    return &state->shapes[idx];
}

// Render all active shapes on the canvas
void render_all_shapes(const EditorState *state, char canvas[HEIGHT][WIDTH]) {
    init_canvas(canvas);
    for (int i = 0; i < state->count; i++) {
        const Shape *s = &state->shapes[i];
        switch (s->type) {
            case SHAPE_LINE:
                draw_line(canvas, s->params.line.x1, s->params.line.y1,
                          s->params.line.x2, s->params.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(canvas, s->params.rect.x, s->params.rect.y,
                               s->params.rect.width, s->params.rect.height);
                break;
            case SHAPE_CIRCLE:
                draw_circle(canvas, s->params.circle.cx, s->params.circle.cy,
                            s->params.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(canvas, s->params.triangle.x1, s->params.triangle.y1,
                              s->params.triangle.x2, s->params.triangle.y2,
                              s->params.triangle.x3, s->params.triangle.y3);
                break;
        }
    }
}

// Textual listing of shapes
void list_shapes(const EditorState *state) {
    if (state->count == 0) {
        printf("\033[1;33m  (No shapes added yet)\033[0m\n");
        return;
    }
    
    for (int i = 0; i < state->count; i++) {
        const Shape *s = &state->shapes[i];
        printf("  [%d] ", i + 1);
        switch (s->type) {
            case SHAPE_LINE:
                printf("\033[1;36mLine\033[0m: from (%d, %d) to (%d, %d)\n",
                       s->params.line.x1, s->params.line.y1,
                       s->params.line.x2, s->params.line.y2);
                break;
            case SHAPE_RECTANGLE:
                printf("\033[1;36mRectangle\033[0m: top-left (%d, %d), width=%d, height=%d\n",
                       s->params.rect.x, s->params.rect.y,
                       s->params.rect.width, s->params.rect.height);
                break;
            case SHAPE_CIRCLE:
                printf("\033[1;36mCircle\033[0m: center (%d, %d), radius=%d\n",
                       s->params.circle.cx, s->params.circle.cy,
                       s->params.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                printf("\033[1;36mTriangle\033[0m: vertices A(%d, %d), B(%d, %d), C(%d, %d)\n",
                       s->params.triangle.x1, s->params.triangle.y1,
                       s->params.triangle.x2, s->params.triangle.y2,
                       s->params.triangle.x3, s->params.triangle.y3);
                break;
        }
    }
}

// Save drawing vector elements to file
int save_drawing(const EditorState *state, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return 0;
    
    fprintf(f, "%d\n", state->count);
    for (int i = 0; i < state->count; i++) {
        const Shape *s = &state->shapes[i];
        fprintf(f, "%d ", s->type);
        switch (s->type) {
            case SHAPE_LINE:
                fprintf(f, "%d %d %d %d\n",
                        s->params.line.x1, s->params.line.y1,
                        s->params.line.x2, s->params.line.y2);
                break;
            case SHAPE_RECTANGLE:
                fprintf(f, "%d %d %d %d\n",
                        s->params.rect.x, s->params.rect.y,
                        s->params.rect.width, s->params.rect.height);
                break;
            case SHAPE_CIRCLE:
                fprintf(f, "%d %d %d\n",
                        s->params.circle.cx, s->params.circle.cy,
                        s->params.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                fprintf(f, "%d %d %d %d %d %d\n",
                        s->params.triangle.x1, s->params.triangle.y1,
                        s->params.triangle.x2, s->params.triangle.y2,
                        s->params.triangle.x3, s->params.triangle.y3);
                break;
        }
    }
    
    fclose(f);
    return 1;
}

// Load drawing vector elements from file
int load_drawing(EditorState *state, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;
    
    int count = 0;
    if (fscanf(f, "%d", &count) != 1) {
        fclose(f);
        return 0;
    }
    
    init_editor(state);
    for (int i = 0; i < count; i++) {
        int type_val;
        if (fscanf(f, "%d", &type_val) != 1) break;
        ShapeType type = (ShapeType)type_val;
        
        if (type == SHAPE_LINE) {
            int x1, y1, x2, y2;
            if (fscanf(f, "%d %d %d %d", &x1, &y1, &x2, &y2) == 4) {
                add_line(state, x1, y1, x2, y2);
            }
        } else if (type == SHAPE_RECTANGLE) {
            int x, y, w, h;
            if (fscanf(f, "%d %d %d %d", &x, &y, &w, &h) == 4) {
                add_rectangle(state, x, y, w, h);
            }
        } else if (type == SHAPE_CIRCLE) {
            int cx, cy, r;
            if (fscanf(f, "%d %d %d", &cx, &cy, &r) == 3) {
                add_circle(state, cx, cy, r);
            }
        } else if (type == SHAPE_TRIANGLE) {
            int x1, y1, x2, y2, x3, y3;
            if (fscanf(f, "%d %d %d %d %d %d", &x1, &y1, &x2, &y2, &x3, &y3) == 6) {
                add_triangle(state, x1, y1, x2, y2, x3, y3);
            }
        }
    }
    
    fclose(f);
    return 1;
}
