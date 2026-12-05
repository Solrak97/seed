//
// Created by luisc on 12/1/2026.
//

#include "init.h"

// limine boilerplate, do not touch!!!
__attribute__((used, section(".limine_requests")));
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0
};

static volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0
};


framebuffer_descriptor_t limine_get_frame_buffer(void) {
    struct limine_framebuffer_response *response = framebuffer_request.response;
    struct limine_framebuffer *fb = response->framebuffers[0];

    return (framebuffer_descriptor_t)
    {
        .address = fb->address,
        .width = fb->width,
        .height = fb->height,
        .pitch = fb->pitch,
        .bpp = fb->bpp,
        .memory_model = fb->memory_model,
        .red_mask_size = fb->red_mask_size,
        .red_mask_shift = fb->red_mask_shift,
        .green_mask_size = fb->green_mask_size,
        .green_mask_shift = fb->green_mask_shift,
        .blue_mask_size = fb->blue_mask_size,
        .blue_mask_shift = fb->blue_mask_shift
    };
}

memory_type_t translate_limine_memory_type(uint64_t type) {
    switch (type) {
        case LIMINE_MEMMAP_USABLE:
            return MEMORY_USABLE;
        case LIMINE_MEMMAP_RESERVED:
            return MEMORY_RESERVED;
        case LIMINE_MEMMAP_ACPI_RECLAIMABLE:
            return MEMORY_ACPI_RECLAIMABLE;
        case LIMINE_MEMMAP_ACPI_NVS:
            return MEMORY_ACPI_NVS;
        case LIMINE_MEMMAP_BAD_MEMORY:
            return MEMORY_BAD;
        case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
            return MEMORY_BOOTLOADER_RECLAIMABLE;
        case LIMINE_MEMMAP_EXECUTABLE_AND_MODULES:
            return MEMORY_KERNEL_AND_MODULES;
        case LIMINE_MEMMAP_FRAMEBUFFER:
            return MEMORY_FRAMEBUFFER;
        case LIMINE_MEMMAP_RESERVED_MAPPED:
            return MEMORY_RESERVED;
        default:
            return MEMORY_UNKNOWN;
    }
}

memory_map_entry_t limine_get_memmap_entry(size_t idx) {
    struct limine_memmap_response *response = memmap_request.response;
    struct limine_memmap_entry *memory_map_entry = response->entries[idx];

    return (memory_map_entry_t)
    {
        .base = memory_map_entry->base,
        .length = memory_map_entry->length,
        .type = translate_limine_memory_type(memory_map_entry->type)
    };
}

memory_map_descriptor_t limine_get_memory_map(void) {
    struct limine_memmap_response *response = memmap_request.response;

    return (memory_map_descriptor_t)
    {
        .entry_count = response->entry_count,
        .get_entry = limine_get_memmap_entry
    };
}

uintptr_t limine_get_hhdm_offset() {
    struct limine_hhdm_response *response = hhdm_request.response;

    return (uintptr_t) response->offset;
}