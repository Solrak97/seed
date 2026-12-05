//
// Created by luisc on 12/3/2026.
//

#include "text.h"
#include "fonts/font8x8basic.h"

#include "../drivers/framebuffer.h"

size_t text_put_char(size_t x, size_t y, char c, color_t fg) {
    if (c >= sizeof(font8x8_basic) / sizeof(font8x8_basic[0])) return 1;

    for (size_t i = 0; i < CHAR_PIXEL_SIZE; i++) {
        for (size_t j = 0; j < CHAR_PIXEL_SIZE; j++) {
            if ( font8x8_basic[c][j] & (1u << i))
                framebuffer_put_pixel(i + x, j + y, fg);


        }
    }

    return 0;

}

size_t text_put_string(size_t x, size_t y, const char* c, color_t fg) {
    for (int i = 0; c[i] != 0; i++) {
        text_put_char(x + i*8, y, c[i], fg);
    }
}
