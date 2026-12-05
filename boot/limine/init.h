//
// Created by luisc on 12/1/2026.
//

#ifndef SEED_INIT_H
#define SEED_INIT_H

#include "limine.h"
#include "framebuffer_descriptor.h"
#include "include/framebuffer_descriptor.h"
#include "include/memory_map_descriptor.h"

framebuffer_descriptor_t limine_get_frame_buffer(void);
memory_map_descriptor_t limine_get_memory_map(void);
size_t limine_get_memory_map_size(void);
uintptr_t limine_get_hhdm_offset();

#endif //SEED_INIT_H
