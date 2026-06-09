#ifndef EDITOR_H
#define EDITOR_H

#include "types.h"

// Struct to hold the state of the editor
typedef struct {
    Shape shapes[MAX_SHAPES];
    int count;
    int next_id;
} EditorState;

// Initialize editor state
void init_editor(EditorState *state);

// Add shape functions
int add_line(EditorState *state, int x1, int y1, int x2, int y2);
int add_rectangle(EditorState *state, int x, int y, int w, int h);
int add_circle(EditorState *state, int cx, int cy, int r);
int add_triangle(EditorState *state, int x1, int y1, int x2, int y2, int x3, int y3);

// Delete shape by user-friendly index (1-based)
int delete_shape_by_index(EditorState *state, int index);

// Get shape by 1-based index
Shape* get_shape_by_index(EditorState *state, int index);

// Render all active shapes onto the canvas
void render_all_shapes(const EditorState *state, char canvas[HEIGHT][WIDTH]);

// List all active shapes textually
void list_shapes(const EditorState *state);

// Persistence: save and load shapes to/from a text file
int save_drawing(const EditorState *state, const char *filename);
int load_drawing(EditorState *state, const char *filename);

#endif // EDITOR_H
