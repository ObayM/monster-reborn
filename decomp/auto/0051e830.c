#include "../decomp.h"

/* adds two 15-bit RGB555 colors with per-channel saturation and stores the result in self */
GAME_FN(0x51e830, THISCALL, uint16_t *, Color555_AddSat, (uint16_t *self, uint16_t *other)) {
    uint16_t self_color = *self;
    uint16_t other_color = *other;

    uint16_t red = (uint16_t)(((self_color >> 7) & 0xF8) + ((other_color >> 7) & 0xF8));
    if (red > 0xFF) {
        red = 0xFF;
    }
    uint8_t red_out = (uint8_t)red & 0xF8;

    uint16_t green = (uint16_t)(((self_color >> 2) & 0xF8) + ((other_color >> 2) & 0xF8));
    if (green > 0xFF) {
        green = 0xFF;
    }
    uint8_t green_out = (uint8_t)green & 0xF8;

    uint8_t blue_self = (uint8_t)self_color << 3;
    uint8_t blue_other = (uint8_t)other_color << 3;
    uint16_t blue = (uint16_t)((uint16_t)blue_self + (uint16_t)blue_other);
    if (blue > 0xFF) {
        blue = 0xFF;
    }
    uint8_t blue_out = (uint8_t)(blue >> 3);

    *self = (uint16_t)(((uint32_t)red_out << 7) | ((uint32_t)green_out << 2) | blue_out);
    return self;
}
