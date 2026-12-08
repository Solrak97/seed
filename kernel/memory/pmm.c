//
// Created by luisc on 12/5/2026.
//


#include "pmm.h"


#include "memory.h"
#include "terminal/terminal.h"
#include "string.h"


// PMM is using a "linked list" of free space
//not really a linked list, but kinda??
static free_extent_t* free_regions_head = NULL;

const free_extent_t *pmm_get_free_regions_head(void) {
    return free_regions_head;
}

void pmm_initialize(memory_map_descriptor_t memory_map) {
    free_extent_t *last_extent = NULL;

    for (uintptr_t i = 0; i < memory_map.entry_count; i++) {
        memory_map_entry_t entry = memory_map.get_entry(i);

        if (entry.type == MEMORY_USABLE) {
            uintptr_t physical_address = entry.base;

            free_extent_t *extent = memory_physical_to_virtual(physical_address);
            extent->frame_count = entry.length / PAGE_SIZE;

            if (free_regions_head == NULL) {
                free_regions_head = extent;
            }

            else {
                last_extent->next = extent;
            }

            last_extent = extent;
        }
    }
}




void print_free_regions() {
    const free_extent_t *current = free_regions_head;

    char buffer[21];
    size_t index = 0;
    size_t total_frames = 0;

    terminal_put_string("\nFree Physical Memory Regions:\n");

    while (current != NULL) {
        terminal_put_string("Region ");
        uint_to_string(index, buffer, 10);
        terminal_put_string(buffer);

        terminal_put_string(" | Physical: 0x");
        uint_to_string(
            memory_virtual_to_physical(current), buffer, 16
        );
        terminal_put_string(buffer);

        terminal_put_string(" | Virtual: 0x");
        uint_to_string((uintptr_t)current, buffer, 16);
        terminal_put_string(buffer);

        terminal_put_string(" | Frames: ");
        uint_to_string(current->frame_count, buffer, 10);
        terminal_put_string(buffer);

        terminal_put_string(" | Bytes: ");
        uint_to_string(
            current->frame_count * PAGE_SIZE, buffer, 10
        );
        terminal_put_string(buffer);

        terminal_put_string(" | Next: 0x");
        uint_to_string((uintptr_t)current->next, buffer, 16);
        terminal_put_string(buffer);

        terminal_put_string("\n");

        total_frames += current->frame_count;
        current = current->next;
        index++;
    }

    terminal_put_string("Total free frames: ");
    uint_to_string(total_frames, buffer, 10);
    terminal_put_string(buffer);
    terminal_put_string("\n");
}

