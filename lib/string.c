//
// Created by luisc on 12/4/2026.
//

#include "string.h"

size_t strlen(const char *str) {
    size_t length = 0;

    while (str[length] != '\0')
        length++;

    return length;
}

static void reverse_string(char *str, size_t length) {
    for (size_t i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void uint_to_string(uint64_t value, char *buffer, uint8_t base) {
    const char digits[] = "0123456789ABCDEF";
    size_t i = 0;

    if (base < 2 || base > 16) {
        buffer[0] = '\0';
        return;
    }

    do {
        buffer[i++] = digits[value % base];
        value /= base;
    } while (value != 0);

    buffer[i] = '\0';

    reverse_string(buffer, i);
}

void int_to_string(int64_t value, char *buffer, uint8_t base) {
    if (base < 2 || base > 16) {
        buffer[0] = '\0';
        return;
    }

    if (value < 0) {
        buffer[0] = '-';
        uint_to_string(0 - (uint64_t)value, buffer + 1, base);
    } else {
        uint_to_string((uint64_t)value, buffer, base);
    }
}