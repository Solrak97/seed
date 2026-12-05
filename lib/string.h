//
// Created by luisc on 12/4/2026.
//

#ifndef SEED_STRING_H
#define SEED_STRING_H

#include <stdint.h>
#include <stddef.h>

size_t strlen(const char *str);

void uint_to_string(uint64_t value, char *buffer, uint8_t base);
void int_to_string(int64_t value, char *buffer, uint8_t base);

#endif //SEED_STRING_H
