//
// Created by luisc on 12/3/2026.
//

#ifndef SEED_TEXT_H
#define SEED_TEXT_H

#include <stdint.h>
#include <stddef.h>
#include "framebuffer.h"
#include "graphics/color.h"

#define CHAR_PIXEL_SIZE 8

size_t text_put_char(size_t x, size_t y, char c, color_t fg);
size_t text_put_string(size_t x, size_t y, const char *s, color_t fg);


#endif //SEED_TEXT_H
