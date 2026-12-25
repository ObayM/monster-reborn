#include "../decomp.h"

/* converts a 32-bit source pixel into a 16-bit destination pixel using per-object and global lookup tables */
GAME_FN(0x51e480, THISCALL, uint32_t, Tinted565_SubKeyed,
        (const uint8_t *self, uint16_t *dst, const uint32_t *src))
{
    uint32_t V, base, b1, b2, b3, combined, H, T, edx, old, eax, edi, res;
    uint16_t lo, sh;
    const uint8_t *tabA;
    const uint16_t *tabB;

    if (*(const uint16_t *)src == *(const uint16_t *)(self + 4))
        return (uint32_t)src;

    V = *src;
    base = (uint32_t)self[0] << 8;
    tabA = (const uint8_t *)ADDR(Pixel_MulTable);
    tabB = (const uint16_t *)0x62ee04;

    b1 = (uint32_t)(tabA[base + ((V >> 8) & 0xf8u)] & 0xf8u);
    b2 = (uint32_t)(tabA[base + ((V >> 3) & 0xfcu)] & 0xfcu);
    b3 = (uint32_t)(tabA[base + (((V & 0xffu) << 3) & 0xffu)] >> 3);

    combined = (((b1 << 5) | b2) << 3) | b3;
    H = ((V >> 16) & 0xfu) << 16;
    T = (uint32_t)tabB[H + combined];
    edx = H | T;

    old = (uint32_t)*dst;

    eax = (~old) >> 1;
    eax &= 0x7befu;

    edi = edx >> 1;
    edi &= 0x7befu;
    eax ^= edi;

    edi = (~old) & edx;
    eax += edi;
    eax &= 0xffff8410u;

    lo = (uint16_t)((eax + 0x3df0u) & 0xffffu);
    sh = (uint16_t)(lo >> 5);
    if (lo & 0x8000u)
        sh |= 0xf800u;
    eax = (uint32_t)(sh & 0xfbffu);
    eax = (eax + 0x200u) ^ 0x3efu;

    res = (eax | old) - (eax | edx);
    *dst = (uint16_t)res;
    return res;
}
