#include "../decomp.h"

/* fills a 4-byte color struct from three byte components plus opaque alpha */
GAME_FN(0x4c4850, THISCALL, void, Color_SetRGB_4c4850, (uint8_t *self, uint32_t r, uint32_t g, uint32_t b)) {
    self[0] = (uint8_t)r;
    self[1] = (uint8_t)g;
    self[2] = (uint8_t)b;
    self[3] = 0xff;
}
