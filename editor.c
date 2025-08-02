#include "editor.h"
#include "display.h"
#include "terminal.h"

struct editor_config config;

void init(void) {
  if (get_window_size(&config.screenrows, &config.screencols) == -1)
    die("get_window_size");
} 