//
// Created by luisc on 12/4/2026.
//

#ifndef SEED_MEMORY_H
#define SEED_MEMORY_H

#include <memory_map_descriptor.h>
#include <stdint.h>
#include <stddef.h>

void memory_initialize(memory_map_descriptor_t descriptor, uintptr_t memory_offset);
size_t memory_get_usable_memory();
size_t memory_get_total_memory();
size_t memory_get_physical_address_limit();
size_t memory_get_physical_memory_limit();
void * memory_physical_to_virtual(uintptr_t physical_address);
uintptr_t memory_virtual_to_physical(void * virtual_address);
void print_memory_map(memory_map_descriptor_t map); // Temporal

#endif //SEED_MEMORY_H
