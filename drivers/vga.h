//
// Created by luisc on 12/1/2026.
//


#ifndef SEED_VGA_H
#define SEED_VGA_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    char character;
    uint8_t attributes;
} vga_cell_t;

static volatile vga_cell_t* vga_address = (vga_cell_t*) 0xB8000;
static size_t vga_cursor_col = 0;
static size_t vga_cursor_row = 0;
static uint8_t vga_color = 0x07;

void vga_putchar(char c);
void vga_print(const char *s);
void vga_clear(void);
void vga_print_hex(int c);
void vga_panic(const char *s);
void vga_set_color(uint8_t color);

#endif