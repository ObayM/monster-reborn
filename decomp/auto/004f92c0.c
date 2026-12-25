#include "../decomp.h"

/* remaps the first three bytes of an object through a 256-entry table selected by index */
GAME_FN(0x4f92c0, THISCALL, void, Pixel32_Fade, (uint8_t *self, int32_t tableIndex)) {
    uint8_t *table = (uint8_t *)ADDR(Pixel_MulTable) + (uint32_t)(tableIndex << 8);
    uint8_t b2;

    self[0] = table[self[0]];
    self[1] = table[self[1]];
    b2 = table[self[2]];
    self[3] = 0;
    self[2] = b2;
}
