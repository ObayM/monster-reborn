#include "../decomp.h"

/* blends three bytes of this with another buffer via a 64K lookup table */
GAME_FN(0x4db5a0, THISCALL, uint8_t *, Pixel24_MixScaled, (uint8_t *self, uint8_t *other, uint32_t scale1, uint32_t scale2)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t offOther = scale1 << 8;
    uint32_t offSelf = scale2 << 8;

    /* read both pixels in full before writing, they may overlap */
    uint8_t self0 = self[0], self1 = self[1], self2 = self[2];
    uint8_t other0 = other[0], other1 = other[1], other2 = other[2];

    uint8_t green = (uint8_t)(tbl[offOther + other1] + tbl[offSelf + self1]);
    uint8_t red = (uint8_t)(tbl[offOther + other0] + tbl[offSelf + self0]);
    uint8_t blue = (uint8_t)(tbl[offOther + other2] + tbl[offSelf + self2]);

    self[1] = green;
    self[2] = blue;
    self[0] = red;
    return self;
}
