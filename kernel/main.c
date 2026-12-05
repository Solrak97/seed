//
// Created by luisc on 12/1/2026.
//

#include "../boot/limine/init.h"
#include <drivers/framebuffer.h>
#include "terminal/terminal.h"

#include "lib/string.h"
#include "memory/memory.h"


int main() {

    memory_initialize(limine_get_memory_map(), limine_get_hhdm_offset());

    framebuffer_descriptor_t fb = limine_get_frame_buffer();
    framebuffer_initialize(fb);
    terminal_initialize(fb.width, fb.height);
    print_memory_map(limine_get_memory_map());


    char buffer[21];

    terminal_put_string("Memory Initialized\n\n\n");

    terminal_put_string("Total memory: ");
    uint_to_string(memory_get_total_memory(), buffer, 10);
    terminal_put_string(buffer);
    terminal_put_string(" bytes\n");

    terminal_put_string("Usable memory: ");
    uint_to_string(memory_get_usable_memory(), buffer, 10);
    terminal_put_string(buffer);
    terminal_put_string(" bytes\n");

    terminal_put_string("Physical memory address limit: 0x");
    uint_to_string(memory_get_physical_address_limit(), buffer, 16);
    terminal_put_string(buffer);
    terminal_put_string("\n");




    while (1) {}
    return 0;
}
