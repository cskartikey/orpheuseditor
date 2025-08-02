#ifndef TERMINAL_H
#define TERMINAL_H

#include "editor.h"
#include <string.h>

struct abuf {
    char *b;
    int len;
  };

#define ABUF_INIT {NULL, 0}

void die(const char *s);
void enable_raw_mode(void);
void disable_raw_mode(void);
void ab_append(struct abuf *ab, const char *s, int len);
void ab_free(struct abuf *ab);

#endif 