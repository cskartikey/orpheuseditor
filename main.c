#include "editor.h"
#include "terminal.h"
#include "display.h"
#include "input.h"

int main(void) {
  enable_raw_mode();
  init();

  while (1) {
    editor_refresh_screen();
    editor_process_keypress();
  }
  return 0;
} 