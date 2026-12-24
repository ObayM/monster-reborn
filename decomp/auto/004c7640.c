#include "../decomp.h"

/* Converts a 16-bit RGB565 color to three bytes (B, G, R) at self, returning self */
GAME_FN(0x4c7640, THISCALL, uint32_t, Color565ToBgr24_4c7640, (uint8_t *self, const uint16_t *src)) {
    uint16_t v = *src;
    self[1] = (uint8_t)((v >> 3) & 0xfc);
    self[2] = (uint8_t)((v >> 8) & 0xf8);
    self[0] = (uint8_t)(v << 3);
    return (uint32_t)(uintptr_t)self;
}
