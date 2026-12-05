//
// Created by luisc on 12/1/2026.
//

#include "framebuffer.h"

static framebuffer_descriptor_t _fb;


static volatile uint8_t *get_pixel_address(size_t x, size_t y) {
    return (volatile uint8_t*) _fb.address + (y * _fb.pitch + x * (_fb.bpp / 8));
}

static uint32_t encode_channel(uint8_t color, uint8_t mask_size, uint8_t mask_shift) {
    uint32_t max_color = (1u << mask_size) - 1;
    uint32_t normalized_color = (color * max_color) / 255;

    return normalized_color << mask_shift;
}

static uint8_t decode_channel(uint32_t color, uint8_t mask_size, uint8_t mask_shift) {
    uint32_t max_color = (1u << mask_size) - 1;
    uint32_t channel = (color >> mask_shift) & max_color;

    return (uint8_t)(((uint64_t)channel * 255) / max_color);
}

static uint32_t encode_color(color_t color) {
    uint32_t red = encode_channel(color.red, _fb.red_mask_size, _fb.red_mask_shift);
    uint32_t green = encode_channel(color.green, _fb.green_mask_size, _fb.green_mask_shift );
    uint32_t blue = encode_channel(color.blue, _fb.blue_mask_size, _fb.blue_mask_shift );

    return red | green | blue;
}

static color_t decode_color(uint32_t color) {
    return (color_t){
        .red = decode_channel(color, _fb.red_mask_size, _fb.red_mask_shift),
        .green = decode_channel(color, _fb.green_mask_size, _fb.green_mask_shift),
        .blue = decode_channel(color, _fb.blue_mask_size, _fb.blue_mask_shift)
    };
}

size_t framebuffer_initialize(framebuffer_descriptor_t fb) {
    if (fb.bpp != FRAMEBUFFER_MAX_BPP) return 1;
    _fb = fb;
    return 0;
}

size_t framebuffer_put_pixel(size_t x, size_t y, color_t color) {
    if (x >= _fb.width || y >= _fb.height) return 1;
    uint32_t encoded_color = encode_color(color);
    *(volatile uint32_t*) get_pixel_address(x, y) = encoded_color;
    return 0;
}

color_t framebuffer_get_pixel(size_t x, size_t y) {
    if (x >= _fb.width || y >= _fb.height) return COLOR_BLACK;

    volatile uint32_t *address =
        (volatile uint32_t *)get_pixel_address(x, y);

    return decode_color(*address);
}

