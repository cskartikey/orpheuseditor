#include "display.h"

void clear_screen(void) {
  write(STDOUT_FILENO, "\x1b[2J", 4);
  // https://viewsourcecode.org/snaptoken/kilo/03.rawInputAndOutput.html#:~:text=So%20if%20you%20have%20an%2080%C3%9724%20size%20terminal%20and%20you%20want%20the%20cursor%20in%20the%20center%20of%20the%20screen
  write(STDOUT_FILENO, "\x1b[H", 3);
}

int get_cursor_position(int *rows, int *cols) {
  char buf[32];
  unsigned int i = 0;

  if (write(STDOUT_FILENO, "\x1b[6n", 4) != 4) return -1;

  while (i < sizeof(buf) - 1) {
    if (read(STDIN_FILENO, &buf[i], 1) != 1) break;
    if (buf[i] == 'R') break;
    i++;
  }
  buf[i] = '\0';
  if (buf[0] != '\x1b' || buf[1] != '[') return -1;
  if (sscanf(&buf[2], "%d;%d", rows, cols) != 2) return -1;
  return 0;
}

int get_window_size(int *rows, int *cols) {
  struct winsize ws;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
    if (write(STDOUT_FILENO, "\x1b[999C\x1b[999B", 12) != 12) return -1;
    return get_cursor_position(rows, cols);
  } else {
    *cols = ws.ws_col;
    *rows = ws.ws_row;
    return 0;
  }
}

void editor_draw_line_number(void) {
  int y;
  char buffer[32];
  for (y = 0; y < config.screenrows; y++) {
    int len = snprintf(buffer, sizeof(buffer), "%d\r\n", y + 1);
    write(STDOUT_FILENO, buffer, len);
  }
}

void editor_refresh_screen(void) {
  clear_screen();
  editor_draw_line_number();
  write(STDOUT_FILENO, "\x1b[H", 3);
} 