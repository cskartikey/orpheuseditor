#ifndef DISPLAY_H
#define DISPLAY_H

#include "editor.h"

void clear_screen(void);
void editor_draw_line_number(void);
void editor_refresh_screen(void);
int get_cursor_position(int *rows, int *cols);
int get_window_size(int *rows, int *cols);

#endif 