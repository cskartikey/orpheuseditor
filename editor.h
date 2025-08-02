#ifndef EDITOR_H
#define EDITOR_H

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#define CTRL_KEY(k) ((k) & 0x1f)

struct editor_config {
  int screenrows;
  int screencols;
  struct termios original_termios;
};

extern struct editor_config config;

void init(void);

#endif 