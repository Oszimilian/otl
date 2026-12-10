#include "common.h"

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

void init_io(void) {
  fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);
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
    *len = read(STDIN_FILENO, buffer, max_len);
}
