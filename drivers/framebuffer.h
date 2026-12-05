//
// Created by luisc on 12/1/2026.
//

#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define FRAMEBUFFER_MAX_BPP 32

#include <stdint.h>
#include <stddef.h>
#include <framebuffer_descriptor.h>
#include "graphics/color.h"

size_t framebuffer_initialize(framebuffer_descriptor_t fb);

size_t framebuffer_put_pixel(size_t x, size_t y, color_t color);
color_t framebuffer_get_pixel(size_t x, size_t y);


#endif