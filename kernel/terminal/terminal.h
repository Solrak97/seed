//
// Created by luisc on 12/3/2026.
//

#ifndef SEED_TERMINAL_H
#define SEED_TERMINAL_H

#include <stdint.h>
#include <stddef.h>
#include "../../graphics/color.h"

uint8_t terminal_initialize(size_t width, size_t height);
void terminal_clear();
void terminal_setfgcolor(color_t fg);
void terminal_setbgcolor(color_t bg);
void terminal_putchar(char c);
void terminal_put_string(const char *str);
void terminal_newline();






#endif //SEED_TERMINAL_H
