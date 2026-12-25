#include "../decomp.h"

/* remaps the three bytes of an object through a 256-entry lookup table selected by the parameter */
GAME_FN(0x4f8650, THISCALL, void, Pixel24_FadeBgr, (uint8_t *self, uint32_t param))
{
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t off = param << 8;
    uint8_t new2 = tbl[off + (uint32_t)self[2]];
    uint8_t new1 = tbl[off + (uint32_t)self[1]];
    uint8_t new0 = tbl[off + (uint32_t)self[0]];

    self[1] = new1;
    self[0] = new0;
    self[2] = new2;
}
