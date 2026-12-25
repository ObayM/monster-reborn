#include "../decomp.h"

/* Blends a table-transformed source color into *dst unless src and this share the same RGB bytes. */
GAME_FN(0x51da00, THISCALL, uint32_t, Keyed24_AddFaded, (uint32_t *self, uint32_t *dst, uint32_t *src))
{
    uint32_t s = *src;

    if (((s ^ *self) & 0xffffffu) == 0) {
        return (uint32_t)src;
    }

    uint32_t b0 = s & 0xffu;
    uint32_t b1 = (s >> 8) & 0xffu;
    uint32_t b2 = (s >> 16) & 0xffu;
    uint32_t b3 = (s >> 24) & 0xffu;

    uint32_t block = b3 << 8;
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t t0 = table[block + b0];
    uint32_t t1 = table[block + b1];
    uint32_t t2 = table[block + b2];
    uint32_t u = t0 | (t1 << 8) | (t2 << 16);

    uint32_t v = *dst & 0xffffffu;

    uint32_t diff = (u ^ v) & 0xfefefeu;
    uint32_t common = u & v;
    uint32_t c = (diff + common * 2u) >> 8;
    c &= 0x010101u;
    c += 0x7f7f7fu;
    c ^= 0x7f7f7fu;

    uint32_t result = ((u - c) + v) | c;

    FIELD(uint16_t, dst, 0) = (uint16_t)result;
    result >>= 16;
    FIELD(uint8_t, dst, 2) = (uint8_t)result;

    return result;
}
