//
// Created by luisc on 12/1/2026.
//

#include "../boot/limine/init.h"
#include <drivers/framebuffer.h>
#include "terminal/terminal.h"

#include "lib/string.h"
#include "memory/memory.h"
#include "memory/pmm.h"


int main() {

    memory_map_descriptor_t map_descriptor = limine_get_memory_map();
    memory_initialize(map_descriptor, limine_get_hhdm_offset());
    pmm_initialize(map_descriptor);

    framebuffer_descriptor_t fb = limine_get_frame_buffer();
    framebuffer_initialize(fb);
    terminal_initialize(fb.width, fb.height);
    print_memory_map(limine_get_memory_map());
    print_free_regions();




    while (1) {}
    return 0;
}
