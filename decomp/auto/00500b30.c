#include "../decomp.h"

/* Combines a 32-bit color at *self with table-transformed bytes of *src */
GAME_FN(0x500b30, THISCALL, uint32_t, Pixel32_AddFaded, (uint32_t *self, uint32_t *src))
{
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t raw = *src;
    uint32_t hi = (raw >> 24) & 0xff;
    uint32_t base = hi << 8;

    uint8_t t0 = tbl[base + ((raw >> 0) & 0xff)];
    uint8_t t1 = tbl[base + ((raw >> 8) & 0xff)];
    uint8_t t2 = tbl[base + ((raw >> 16) & 0xff)];

    uint32_t b = (uint32_t)t0 | ((uint32_t)t1 << 8) | ((uint32_t)t2 << 16);

    uint32_t a = *self;
    uint32_t e = ((a ^ b) & 0x00fefefeU) + ((a & b) << 1);
    e = (e >> 8) & 0x00010101U;
    e = (e + 0x007f7f7fU) ^ 0x007f7f7fU;

    *self = ((a - e) + b) | e;
    return (uint32_t)self;
}
