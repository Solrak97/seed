//
// Created by luisc on 12/5/2026.
//

#ifndef SEED_PMM_H
#define SEED_PMM_H

#include <stdint.h>
#include <stddef.h>
#include "include/memory_map_descriptor.h"



#define PAGE_SIZE 4096ULL

typedef struct free_extent {
    size_t frame_count;
    struct free_extent *next;
} free_extent_t;

void pmm_initialize(memory_map_descriptor_t memory_map);
void print_free_regions();


#endif //SEED_PMM_H
