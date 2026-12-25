#include "../decomp.h"

/* looks up each of the first three bytes through a 256-entry table selected by the index argument */
GAME_FN(0x5003c0, THISCALL, void, Pixel32_FadeOpaque, (uint8_t *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t v0 = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[0]);
    uint8_t v1 = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[1]);
    uint8_t v2 = *(uint8_t *)(ADDR(Pixel_MulTable) + base + self[2]);
    self[0] = v0;
    self[1] = v1;
    self[3] = 0xff;
    self[2] = v2;
}
