#include "../decomp.h"

/* remaps the first three bytes of this object through a 256-entry table selected by the argument */
GAME_FN(0x4f7fa0, THISCALL, uint32_t, Pixel24_Fade, (uint8_t *self, int32_t tableIndex)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t base = (uint32_t)tableIndex << 8;
    uint8_t map0 = tbl[base + self[0]];
    uint8_t map1 = tbl[base + self[1]];
    uint8_t map2 = tbl[base + self[2]];

    self[1] = map1;
    self[2] = map2;
    self[0] = map0;
    return (uint32_t)(uintptr_t)self;
}
