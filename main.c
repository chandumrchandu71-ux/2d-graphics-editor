#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "graphics.h"
#include "editor.h"

// Safe integer scanner that prevents infinite loops on bad console input
int get_int_input(const char *prompt, int min_val, int max_val) {
    int val;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        if (sscanf(buffer, "%d", &val) != 1) {
            printf("\033[1;31m  Invalid input. Please enter a valid integer.\033[0m\n");
            continue;
        }
        if (val < min_val || val > max_val) {
            printf("\033[1;31m  Value out of range (%d to %d). Try again.\033[0m\n", min_val, max_val);
            continue;
        }
        return val;
    }
}

// Safe string scanner that strips newlines
void get_str_input(const char *prompt, char *buffer, int max_len) {
    printf("%s", prompt);
    if (fgets(buffer, max_len, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

// Sub-menu for adding shapes
void handle_add_shape(EditorState *state) {
    while (1) {
        printf("\n\033[1;36m--- Add a Graphical Object ---\033[0m\n");
        printf("  1. \033[1;32mLine\033[0m (Bresenham Algorithm)\n");
        printf("  2. \033[1;32mRectangle\033[0m (Outline)\n");
        printf("  3. \033[1;32mCircle\033[0m (Midpoint Circle Algorithm)\n");
        printf("  4. \033[1;32mTriangle\033[0m (3 Connected Vertices)\n");
        printf("  5. Back to Main Menu\n");
        
        int choice = get_int_input("\033[1;33mSelect option (1-5): \033[0m", 1, 5);
        if (choice == 5) return;
        
        switch (choice) {
            case 1: {
                int x1 = get_int_input("  Enter Start X1 (0-79): ", 0, WIDTH - 1);
                int y1 = get_int_input("  Enter Start Y1 (0-24): ", 0, HEIGHT - 1);
                int x2 = get_int_input("  Enter End X2 (0-79): ", 0, WIDTH - 1);
                int y2 = get_int_input("  Enter End Y2 (0-24): ", 0, HEIGHT - 1);
                if (add_line(state, x1, y1, x2, y2)) {
                    printf("\033[1;32m  Line added successfully!\033[0m\n");
                } else {
                    printf("\033[1;31m  Failed to add line. List is full.\033[0m\n");
                }
                break;
            }
            case 2: {
                int x = get_int_input("  Enter Top-Left X (0-79): ", 0, WIDTH - 1);
                int y = get_int_input("  Enter Top-Left Y (0-24): ", 0, HEIGHT - 1);
                int w = get_int_input("  Enter Width (1-80): ", 1, WIDTH);
                int h = get_int_input("  Enter Height (1-25): ", 1, HEIGHT);
                if (add_rectangle(state, x, y, w, h)) {
                    printf("\033[1;32m  Rectangle added successfully!\033[0m\n");
                } else {
                    printf("\033[1;31m  Failed to add rectangle. List is full.\033[0m\n");
                }
                break;
            }
            case 3: {
                int cx = get_int_input("  Enter Center CX (0-79): ", 0, WIDTH - 1);
                int cy = get_int_input("  Enter Center CY (0-24): ", 0, HEIGHT - 1);
                int r = get_int_input("  Enter Radius (0-30): ", 0, 30);
                if (add_circle(state, cx, cy, r)) {
                    printf("\033[1;32m  Circle added successfully!\033[0m\n");
                } else {
                    printf("\033[1;31m  Failed to add circle. List is full.\033[0m\n");
                }
                break;
            }
            case 4: {
                int x1 = get_int_input("  Enter Vertex A X (0-79): ", 0, WIDTH - 1);
                int y1 = get_int_input("  Enter Vertex A Y (0-24): ", 0, HEIGHT - 1);
                int x2 = get_int_input("  Enter Vertex B X (0-79): ", 0, WIDTH - 1);
                int y2 = get_int_input("  Enter Vertex B Y (0-24): ", 0, HEIGHT - 1);
                int x3 = get_int_input("  Enter Vertex C X (0-79): ", 0, WIDTH - 1);
                int y3 = get_int_input("  Enter Vertex C Y (0-24): ", 0, HEIGHT - 1);
                if (add_triangle(state, x1, y1, x2, y2, x3, y3)) {
                    printf("\033[1;32m  Triangle added successfully!\033[0m\n");
                } else {
                    printf("\033[1;31m  Failed to add triangle. List is full.\033[0m\n");
                }
                break;
            }
        }
    }
}

// Delete shape flow
void handle_delete_shape(EditorState *state) {
    printf("\n\033[1;36m--- Delete a Graphical Object ---\033[0m\n");
    list_shapes(state);
    if (state->count == 0) return;
    
    int index = get_int_input("\033[1;33mEnter the item number to delete: \033[0m", 1, state->count);
    if (delete_shape_by_index(state, index)) {
        printf("\033[1;32m  Shape [%d] deleted successfully!\033[0m\n", index);
    } else {
        printf("\033[1;31m  Error deleting shape.\033[0m\n");
    }
}

// Modify shape flow
void handle_modify_shape(EditorState *state) {
    printf("\n\033[1;36m--- Modify a Graphical Object ---\033[0m\n");
    list_shapes(state);
    if (state->count == 0) return;
    
    int index = get_int_input("\033[1;33mEnter the item number to modify: \033[0m", 1, state->count);
    Shape *s = get_shape_by_index(state, index);
    if (!s) {
        printf("\033[1;31m  Error: Shape not found.\033[0m\n");
        return;
    }
    
    printf("\n  Modifying ");
    switch (s->type) {
        case SHAPE_LINE:
            printf("Line from (%d, %d) to (%d, %d)\n", s->params.line.x1, s->params.line.y1, s->params.line.x2, s->params.line.y2);
            s->params.line.x1 = get_int_input("  Enter new X1 (0-79): ", 0, WIDTH - 1);
            s->params.line.y1 = get_int_input("  Enter new Y1 (0-24): ", 0, HEIGHT - 1);
            s->params.line.x2 = get_int_input("  Enter new X2 (0-79): ", 0, WIDTH - 1);
            s->params.line.y2 = get_int_input("  Enter new Y2 (0-24): ", 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("Rectangle top-left (%d, %d), width=%d, height=%d\n", s->params.rect.x, s->params.rect.y, s->params.rect.width, s->params.rect.height);
            s->params.rect.x = get_int_input("  Enter new Top-Left X (0-79): ", 0, WIDTH - 1);
            s->params.rect.y = get_int_input("  Enter new Top-Left Y (0-24): ", 0, HEIGHT - 1);
            s->params.rect.width = get_int_input("  Enter new Width (1-80): ", 1, WIDTH);
            s->params.rect.height = get_int_input("  Enter new Height (1-25): ", 1, HEIGHT);
            break;
        case SHAPE_CIRCLE:
            printf("Circle center (%d, %d), radius=%d\n", s->params.circle.cx, s->params.circle.cy, s->params.circle.radius);
            s->params.circle.cx = get_int_input("  Enter new Center CX (0-79): ", 0, WIDTH - 1);
            s->params.circle.cy = get_int_input("  Enter new Center CY (0-24): ", 0, HEIGHT - 1);
            s->params.circle.radius = get_int_input("  Enter new Radius (0-30): ", 0, 30);
            break;
        case SHAPE_TRIANGLE:
            printf("Triangle A(%d, %d), B(%d, %d), C(%d, %d)\n", s->params.triangle.x1, s->params.triangle.y1, s->params.triangle.x2, s->params.triangle.y2, s->params.triangle.x3, s->params.triangle.y3);
            s->params.triangle.x1 = get_int_input("  Enter new Vertex A X (0-79): ", 0, WIDTH - 1);
            s->params.triangle.y1 = get_int_input("  Enter new Vertex A Y (0-24): ", 0, HEIGHT - 1);
            s->params.triangle.x2 = get_int_input("  Enter new Vertex B X (0-79): ", 0, WIDTH - 1);
            s->params.triangle.y2 = get_int_input("  Enter new Vertex B Y (0-24): ", 0, HEIGHT - 1);
            s->params.triangle.x3 = get_int_input("  Enter new Vertex C X (0-79): ", 0, WIDTH - 1);
            s->params.triangle.y3 = get_int_input("  Enter new Vertex C Y (0-24): ", 0, HEIGHT - 1);
            break;
    }
    printf("\033[1;32m  Shape modified successfully!\033[0m\n");
}

// File persistence handlers
void handle_save_drawing(const EditorState *state) {
    char filename[256];
    printf("\n\033[1;36m--- Save Drawing to File ---\033[0m\n");
    get_str_input("  Enter file path/name (e.g. my_picture.txt): ", filename, sizeof(filename));
    
    if (strlen(filename) == 0) {
        printf("\033[1;31m  Invalid filename.\033[0m\n");
        return;
    }
    
    if (save_drawing(state, filename)) {
        printf("\033[1;32m  Drawing saved successfully to '%s'!\033[0m\n", filename);
    } else {
        printf("\033[1;31m  Failed to save drawing to '%s'. Check folder write permissions.\033[0m\n", filename);
    }
}

void handle_load_drawing(EditorState *state) {
    char filename[256];
    printf("\n\033[1;36m--- Load Drawing from File ---\033[0m\n");
    get_str_input("  Enter file path/name (e.g. my_picture.txt): ", filename, sizeof(filename));
    
    if (strlen(filename) == 0) {
        printf("\033[1;31m  Invalid filename.\033[0m\n");
        return;
    }
    
    if (load_drawing(state, filename)) {
        printf("\033[1;32m  Drawing loaded successfully from '%s'!\033[0m\n", filename);
    } else {
        printf("\033[1;31m  Failed to load drawing from '%s'. File may not exist.\033[0m\n", filename);
    }
}

int main() {
    EditorState editor;
    char canvas[HEIGHT][WIDTH];
    init_editor(&editor);
    
    // Enable ANSI escape sequence processing on Windows virtual terminal (if supported)
    // Normally, Windows 10/11 handles this, but standard C printf can just write the sequences.
    
    // Welcoming screen
    printf("\033[2J\033[H"); // Clear screen and home cursor
    printf("\033[1;36m=========================================================\033[0m\n");
    printf("\033[1;32m           2D GRAPHICS VECTOR-CANVAS EDITOR IN C         \033[0m\n");
    printf("\033[1;36m=========================================================\033[0m\n");
    printf("  Draw lines, rectangles, circles, and triangles onto a\n");
    printf("  %dx%d grid of character pixels using coordinates.\n", WIDTH, HEIGHT);
    printf("  Active shapes are saved as a vector list, allowing you to\n");
    printf("  delete or modify them at any time without shape corruption.\n");
    printf("\033[1;36m=========================================================\033[0m\n");
    
    while (1) {
        printf("\n\033[1;36m=================== MAIN MENU ===================\033[0m\n");
        printf("  1. \033[1;32mAdd\033[0m a shape (Line, Rect, Circle, Triangle)\n");
        printf("  2. \033[1;32mDelete\033[0m an existing shape\n");
        printf("  3. \033[1;32mModify\033[0m an existing shape's parameters\n");
        printf("  4. \033[1;32mDisplay\033[0m current canvas drawing\n");
        printf("  5. \033[1;32mClear\033[0m canvas (delete all shapes)\n");
        printf("  6. \033[1;32mSave\033[0m drawing to file\n");
        printf("  7. \033[1;32mLoad\033[0m drawing from file\n");
        printf("  8. \033[1;31mExit\033[0m program\n");
        printf("\033[1;36m=================================================\033[0m\n");
        
        int choice = get_int_input("\033[1;33mSelect option (1-8): \033[0m", 1, 8);
        
        switch (choice) {
            case 1:
                handle_add_shape(&editor);
                break;
            case 2:
                handle_delete_shape(&editor);
                break;
            case 3:
                handle_modify_shape(&editor);
                break;
            case 4:
                render_all_shapes(&editor, canvas);
                printf("\n\033[1;36m--- Canvas Rendering (%d active objects) ---\033[0m\n", editor.count);
                display_canvas(canvas);
                break;
            case 5: {
                int confirm = get_int_input("\033[1;31m  Are you sure you want to clear all shapes? (1=Yes, 0=No): \033[0m", 0, 1);
                if (confirm == 1) {
                    init_editor(&editor);
                    printf("\033[1;32m  Canvas cleared.\033[0m\n");
                }
                break;
            }
            case 6:
                handle_save_drawing(&editor);
                break;
            case 7:
                handle_load_drawing(&editor);
                break;
            case 8:
                printf("\n\033[1;32m  Thank you for using the 2D Graphics Editor! Goodbye!\033[0m\n\n");
                return 0;
        }
    }
    return 0;
}
