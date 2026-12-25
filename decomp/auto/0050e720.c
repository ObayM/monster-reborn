#include "../decomp.h"

/* subtracts three table-decoded bytes from a 4-byte value in place, clamping underflow to zero */
GAME_FN(0x50e720, THISCALL, uint32_t, Pixel32_SubFadedBgr, (uint8_t *self, uint32_t *encoded)) {
    uint32_t v = *encoded;
    uint32_t row = ((v >> 24) & 0xff) << 8;
    uint32_t t2 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + ((v >> 16) & 0xff));
    uint32_t t1 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + ((v >> 8) & 0xff));
    uint32_t t0 = *(const uint8_t *)(ADDR(Pixel_MulTable) + row + (v & 0xff));

    uint32_t r0 = (uint32_t)self[0] - t2;
    if ((uint16_t)r0 > 0xff) r0 = 0;
    uint32_t r1 = (uint32_t)self[1] - t1;
    if ((uint16_t)r1 > 0xff) r1 = 0;
    uint32_t r2 = (uint32_t)self[2] - t0;
    if ((uint16_t)r2 > 0xff) r2 = 0;

    self[0] = (uint8_t)r0;
    self[1] = (uint8_t)r1;
    self[2] = (uint8_t)r2;
    self[3] = 0;
    return (uint32_t)self;
}
