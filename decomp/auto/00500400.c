#include "../decomp.h"

/* remaps three color channels through a 256x256 byte table, then blends them in place with the existing 24-bit color */
GAME_FN(0x500400, THISCALL, uint8_t *, Pixel24_AddFaded, (uint8_t *self, const uint8_t *src)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t old = *(const uint32_t *)self & 0xffffffu;
    uint32_t row = (uint32_t)src[3] << 8;
    uint32_t r0 = tbl[row + src[0]];
    uint32_t r1 = tbl[row + src[1]];
    uint32_t r2 = tbl[row + src[2]];
    uint32_t t = r0 | (r1 << 8) | (r2 << 16);
    uint32_t esi = t ^ old;
    uint32_t ecx = t & old;
    esi &= 0xfefefeu;
    esi = esi + ecx * 2u;
    esi >>= 8;
    esi &= 0x10101u;
    esi += 0x7f7f7fu;
    esi ^= 0x7f7f7fu;
    uint32_t out = t - esi;
    out += old;
    out |= esi;
    *(uint16_t *)self = (uint16_t)out;
    self[2] = (uint8_t)(out >> 16);
    return self;
}
