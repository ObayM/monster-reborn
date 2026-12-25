#include "../decomp.h"

/* Nearest system palette index. */
GAME_FN(0x4b1140, THISCALL, void, Pixel8_From555, (uint8_t *self, uint16_t *src)) {
    uint32_t color = *src;
    *self = *(uint8_t *)(ADDR(Palette_Nearest555) + color);
}
