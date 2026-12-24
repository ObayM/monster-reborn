#include "../decomp.h"

/* expands an RGB565 word into left-aligned 5/6/5-bit bytes at self[0..2] */
GAME_FN(0x4c7680, THISCALL, void, Color565ToRGB888_4c7680, (uint8_t *self, const uint16_t *src)) {
    uint8_t lo = *(const uint8_t *)src;
    uint16_t v = *(const uint16_t *)src;
    uint8_t blue = (uint8_t)(lo << 3);

    self[1] = (uint8_t)((v >> 3) & 0xfc);
    self[0] = (uint8_t)((v >> 8) & 0xf8);
    self[2] = blue;
}
