//
// Created by luisc on 12/1/2026.
//

#include "vga.h"

static volatile vga_cell_t* get_current_vga_cursor_pos(void) {
    return vga_address + (vga_cursor_row * 80 + vga_cursor_col);
}

void vga_putchar(char c) {
    volatile vga_cell_t *cpos = get_current_vga_cursor_pos();
    vga_cell_t cell;
    cell.character = c;
    cell.attributes = vga_color;

    *cpos = cell;
    vga_cursor_col++;
}

void vga_print(const char *s) {
    for (; *s; s++) {
        vga_putchar(*s);
    }
}