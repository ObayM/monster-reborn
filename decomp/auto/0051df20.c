#include "../decomp.h"

/* maps a 32-bit color through two palette tables and blends it into a 16-bit pixel */
GAME_FN(0x51df20, THISCALL, uint32_t, Tinted565_Sub,
        (const uint8_t *self, uint16_t *dst, const uint32_t *src))
{
    uint32_t v = *src;
    uint32_t row = ((uint32_t)self[0]) << 8;

    uint32_t t1 = (uint32_t)(*(const uint8_t *)(ADDR(Pixel_MulTable) + row + ((v >> 8) & 0xf8u)) & 0xf8u);
    uint32_t t2 = (uint32_t)(*(const uint8_t *)(ADDR(Pixel_MulTable) + row + ((v >> 3) & 0xfcu)) & 0xfcu);
    uint32_t t3 = (uint32_t)(*(const uint8_t *)(ADDR(Pixel_MulTable) + row + (((v & 0xffu) << 3) & 0xffu)) >> 3);

    uint32_t combo = (((t1 << 5) | t2) << 3) | t3;
    uint32_t idx = (((v >> 16) & 0xfu) << 16) | combo;

    uint32_t word = (uint32_t)*(const uint16_t *)(0x62ee04u + idx * 2u);
    uint32_t edx = (((v >> 16) & 0xfu) << 16) | word;
    uint32_t cx = (uint32_t)*dst;

    uint32_t eax = ((~cx) >> 1) & 0x7befu;
    uint32_t edi = (edx >> 1) & 0x7befu;
    eax ^= edi;

    edi = (~cx) & edx;
    eax += edi;
    eax &= 0xffff8410u;

    uint16_t ax = (uint16_t)((uint16_t)eax + 0x3df0u);
    uint16_t shifted = (ax & 0x8000u) ? (uint16_t)((ax >> 5) | 0xf800u)
                                      : (uint16_t)(ax >> 5);

    eax = ((uint32_t)shifted) & 0x0000fbffu;
    uint32_t blend = (eax + 0x200u) ^ 0x3efu;

    uint32_t result = (blend | cx) - (blend | edx);
    *dst = (uint16_t)result;
    return result;
}
