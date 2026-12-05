//
// Created by luisc on 12/4/2026.
//

#include "memory.h"
#include "lib/string.h"
#include "terminal/terminal.h"

size_t total_memory;
size_t usable_memory;
size_t physical_address_limit;
uintptr_t memory_offset;

void memory_initialize(memory_map_descriptor_t descriptor, uintptr_t _memory_offset) {\
    memory_offset = _memory_offset;
    for (size_t i = 0; i < descriptor.entry_count; i++) {
        memory_map_entry_t entry = descriptor.get_entry(i);
        if (entry.type == MEMORY_USABLE)
            usable_memory += entry.length;
        total_memory += entry.length;

        uint64_t end = entry.base + entry.length;
        if (end > physical_address_limit) {
            physical_address_limit = end;
        }
    }
}

size_t memory_get_total_memory() {
    return total_memory;
}

size_t memory_get_usable_memory() {
    return usable_memory;
}

size_t memory_get_physical_address_limit() {
    return physical_address_limit;
}

void *memory_physical_to_virtual(uintptr_t physical_address) {
    return (void *) physical_address + memory_offset;
}

uintptr_t memory_virtual_to_physical(void * virtual_address) {
    return (uintptr_t) virtual_address - memory_offset;
}


static const char *memory_type_to_string(memory_type_t type) {
    switch (type) {
        case MEMORY_USABLE:
            return "USABLE";
        case MEMORY_RESERVED:
            return "RESERVED";
        case MEMORY_ACPI_RECLAIMABLE:
            return "ACPI_RECLAIMABLE";
        case MEMORY_ACPI_NVS:
            return "ACPI_NVS";
        case MEMORY_BAD:
            return "BAD_MEMORY";
        case MEMORY_BOOTLOADER_RECLAIMABLE:
            return "BOOTLOADER_RECLAIMABLE";
        case MEMORY_KERNEL_AND_MODULES:
            return "KERNEL_AND_MODULES";
        case MEMORY_FRAMEBUFFER:
            return "FRAMEBUFFER";
        default:
            return "UNKNOWN";
    }
}

void print_memory_map(memory_map_descriptor_t map) {
    char buffer[21];

    terminal_put_string("\nPhysical Memory Map\n");
    terminal_put_string("-------------------\n");

    for (size_t i = 0; i < map.entry_count; i++) {
        memory_map_entry_t entry = map.get_entry(i);

        terminal_put_string("Region ");
        uint_to_string(i, buffer, 10);
        terminal_put_string(buffer);

        terminal_put_string(" | Base: 0x");
        uint_to_string(entry.base, buffer, 16);
        terminal_put_string(buffer);

        terminal_put_string(" | Length: ");
        uint_to_string(entry.length, buffer, 10);
        terminal_put_string(buffer);

        terminal_put_string(" | Type: ");
        terminal_put_string(memory_type_to_string(entry.type));

        terminal_put_string("\n");
    }
}
