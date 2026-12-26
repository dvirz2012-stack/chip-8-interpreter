#include "parser.h"

void clear_screen(uint8_t *display[64 * 32]) {
    int length = sizeof(display) / sizeof(display[0]);
    for (int i = 0; i < length; i++) {
        display[i] = 0;
    }
}