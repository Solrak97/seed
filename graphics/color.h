//
// Created by luisc on 12/3/2026.
//

#ifndef SEED_COLORS_H
#define SEED_COLORS_H

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} color_t;

#define COLOR_BLACK ((color_t){0, 0, 0})
#define COLOR_WHITE ((color_t){255, 255, 255})
#define COLOR_RED   ((color_t){255, 0, 0})
#define COLOR_GREEN ((color_t){0, 255, 0})
#define COLOR_BLUE  ((color_t){0, 0, 255})

#endif //SEED_COLORS_H
