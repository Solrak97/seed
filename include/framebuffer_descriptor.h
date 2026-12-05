//
// Created by luisc on 12/1/2026.
//

#ifndef SEED_FRAMEBUFFER_DESCRIPTOR_H
#define SEED_FRAMEBUFFER_DESCRIPTOR_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    volatile void *address;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint16_t bpp;
    uint8_t memory_model;
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;
} framebuffer_descriptor_t;
#endif //SEED_FRAMEBUFFER_DESCRIPTOR_H
