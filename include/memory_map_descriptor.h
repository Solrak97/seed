//
// Created by luisc on 12/4/2026.
//

#ifndef SEED_MEMORY_MAP_H
#define SEED_MEMORY_MAP_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    MEMORY_UNKNOWN,
    MEMORY_USABLE,
    MEMORY_RESERVED,
    MEMORY_ACPI_RECLAIMABLE,
    MEMORY_ACPI_NVS,
    MEMORY_BAD,
    MEMORY_BOOTLOADER_RECLAIMABLE,
    MEMORY_KERNEL_AND_MODULES,
    MEMORY_FRAMEBUFFER
} memory_type_t;

typedef struct {
    uint64_t base;
    uint64_t length;
    memory_type_t type;
} memory_map_entry_t;

typedef struct {
    size_t entry_count;
    memory_map_entry_t (*get_entry)(size_t index);
}
memory_map_descriptor_t;



#endif //SEED_MEMORY_MAP_H
