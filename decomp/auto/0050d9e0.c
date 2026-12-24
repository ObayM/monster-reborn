#include "../decomp.h"

/* Maps the input bytes through a selected 256-byte table and blends the result into the low 24 bits of *self */
GAME_FN(0x50d9e0, THISCALL, uint32_t *, Color_TransformPalette_50d9e0, (uint32_t *self, const uint8_t *in)) {
    uint32_t b0 = FIELD(uint8_t, in, 0);
    uint32_t b1 = FIELD(uint8_t, in, 1);
    uint32_t b2 = FIELD(uint8_t, in, 2);
    uint32_t base = (uint32_t)FIELD(uint8_t, in, 3) << 8;

    const uint8_t *table = (const uint8_t *)0x00a2ee04;
    uint32_t t0 = table[base + b0];
    uint32_t t1 = table[base + b1];
    uint32_t t2 = table[base + b2];
    uint32_t mapped = t0 | (t1 << 8) | (t2 << 16);

    uint32_t dst = FIELD(uint32_t, self, 0) & 0xffffffu;
    uint32_t notDst = ~dst;

    uint32_t x = (notDst ^ mapped) & 0xfefefeu;
    uint32_t y = notDst & mapped;
    x = x + y * 2u;
    x >>= 8;
    x &= 0x10101u;
    x = (x + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t a = mapped | x;
    uint32_t b = dst | x;
    uint32_t result = b - a;

    FIELD(uint16_t, self, 0) = (uint16_t)result;
    FIELD(uint8_t, self, 2) = (uint8_t)(result >> 16);

    return self;
}
