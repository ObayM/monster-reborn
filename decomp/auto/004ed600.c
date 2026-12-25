#include "../decomp.h"

/* combines two 16-bit values through byte and word lookup tables indexed by the two tables and two nibbles */
GAME_FN(0x4ed600, THISCALL, void, Pixel565_MixPattern, (void *self, uint16_t *out, uint16_t *in, uint32_t p3, uint32_t p4)) {
    const uint8_t *tbl = *(const uint8_t **)self;
    uint32_t idx = ((p4 & 0xf) << 4) + (p3 & 0xf);
    uint32_t b = tbl[idx];
    uint32_t hi = ((const uint8_t *)in)[2];
    uint32_t e = ((b << 4) + hi) << 4;
    uint32_t t = *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + e);
    t &= 0xf0;
    t <<= 12;
    uint32_t esi = (t ^ 0xf0000u) + (uint32_t)(*out);
    uint32_t edi = (uint32_t)(*in) + t;
    uint16_t r0 = *(const uint16_t *)(uintptr_t)(0x62ee04u + esi * 2);
    uint16_t r1 = *(const uint16_t *)(uintptr_t)(0x62ee04u + edi * 2);
    *out = (uint16_t)(r0 + r1);
}
