#include "common.h"

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>

static struct termios orig_termios;

static void restore_io(void) {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void init_io(void) {
  fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);

  // Deliver keys immediately (no line buffering) and don't echo them
  if (tcgetattr(STDIN_FILENO, &orig_termios) == 0) {
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    atexit(restore_io);
  }
}

void tx_buffer(const char* buffer, uint32_t len) {
    for (uint32_t i = 0; i < len; i++) {
        if (buffer != NULL) {
            putchar(buffer[i]);
        } else {
            putchar(' ');
        }
    }

    fflush(stdout);
}

void rx_buffer(char* buffer, uint32_t* len, uint32_t max_len) {
    ssize_t n = read(STDIN_FILENO, buffer, max_len);
    *len = n > 0 ? (uint32_t)n : 0;
}
