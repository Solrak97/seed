//
// Created by luisc on 12/3/2026.
//

#include <stdint.h>
#include <stddef.h>
#include "figures.h"
#include "framebuffer.h"


void figures_fill_rectangle(size_t x, size_t y,
                            size_t width, size_t height,
                            color_t color) {
    for (size_t j = y; j < y + height; ++j) {
        for (size_t i = x; i < x + width; ++i) {
            framebuffer_put_pixel(i, j, color);
        }
    }
}
