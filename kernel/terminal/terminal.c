//
// Created by luisc on 12/3/2026.
//


#include "terminal.h"

#include "graphics/figures.h"
#include "graphics/text.h"
#include "drivers/framebuffer.h"
#include "graphics/text.h"
#include "graphics/figures.h"



uint8_t cols, rows;
static color_t foreground_color, background_color;
size_t terminal_width, terminal_height;
uint8_t cell_width, cell_height;
uint8_t cell_v_padding, cell_h_padding;
uint8_t cursor_x, cursor_y;

void terminal_setfgcolor(const color_t fg) {
    foreground_color = fg;
}
void terminal_setbgcolor(const color_t bg) {
    background_color = bg;
}

void terminal_putchar(const char c) {
    if (c == '\n') {
        terminal_newline();
        return;
    }

    if (c == '\r') {
        cursor_x = 0;
        return;
    }

    if (cursor_x >= cols) {
        terminal_newline();
    }

    size_t cell_x = cursor_x * cell_width;
    size_t cell_y = cursor_y * cell_height;

    size_t padded_x = cell_x + cell_h_padding;
    size_t padded_y = cell_y + cell_v_padding;

    figures_fill_rectangle(cell_x, cell_y,
        cell_width, cell_height, background_color);

    text_put_char(padded_x, padded_y, c, foreground_color);

    cursor_x++;
}

void terminal_clear() {
    for (size_t row = 0; row < terminal_height; ++row) {
        for (size_t col = 0; col < terminal_width; ++col) {
            framebuffer_put_pixel(col, row, COLOR_BLACK);
        }
    }
    cursor_x = cursor_y = 0;
}

void wrapp_rows(void) {
    for (size_t row = 0; row < terminal_height - cell_height; ++row) {
        for (size_t col = 0; col < terminal_width; ++col) {
            color_t color = framebuffer_get_pixel(col, row + cell_height);
            framebuffer_put_pixel(col, row, color);
        }
    }

    figures_fill_rectangle(
        0,
        terminal_height - cell_height,
        terminal_width,
        cell_height,
        background_color
    );
}

void terminal_newline(void) {
    cursor_x = 0;
    cursor_y++;

    if (cursor_y >= rows) {
        wrapp_rows();
        cursor_y = rows - 1;
    }
}

void terminal_put_string(const char *str) {
    for (char c = *str; c != '\0'; c = *++str) {
        terminal_putchar(c);
    }
}

uint8_t terminal_initialize(size_t _terminal_width, size_t _terminal_height) {

    terminal_width = _terminal_width;
    terminal_height = _terminal_height;

    cell_v_padding = 2;
    cell_h_padding = 0;

    cell_width  = CHAR_PIXEL_SIZE + 2 * cell_h_padding;
    cell_height = CHAR_PIXEL_SIZE + 2 * cell_v_padding;

    cursor_x = cursor_y = 0;

    foreground_color = COLOR_GREEN;
    background_color = COLOR_BLACK;

    cols = terminal_width / cell_width;
    rows = terminal_height / cell_height;

    terminal_clear();
    return 0;
}