//
// Created by luisc on 12/5/2026.
//

#ifndef SEED_PMM_H
#define SEED_PMM_H

#include <stdint.h>
#include <stddef.h>

#define PAGE_SIZE 4096ULL

typedef struct {
    size_t frame_count;
    struct free_extent *next;
} free_extent_t;
void pmm_initialize();


#endif //SEED_PMM_H
