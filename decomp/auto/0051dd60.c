#include "../decomp.h"

/* mixes the word at pOut using a table lookup unless the key word matches *this */
GAME_FN(0x51dd60, THISCALL, void, Keyed565_SubFaded, (uint32_t self, uint16_t *pOut, uint16_t *pKey))
{
    uint16_t key = pKey[0];
    if (key == *(uint16_t *)self)
        return;

    uint32_t b = *(uint8_t *)((uint8_t *)pKey + 2) & 0xFu;
    uint32_t outw = *pOut;
    uint32_t idx = (b << 16) + (uint32_t)key;
    uint32_t ecx = (self & 0xFFFF0000u) | outw;
    uint32_t eax = ~ecx;
    uint16_t v = ((const uint16_t *)0x62ee04u)[idx];
    uint32_t edx = (idx & 0xFFFF0000u) | (uint32_t)v;
    uint32_t edi = edx;

    eax = (eax >> 1) | (eax & 0x80000000u);
    edi >>= 1;
    eax &= 0x7befu;
    edi &= 0x7befu;
    eax ^= edi;

    edi = (~ecx) & edx;
    eax += edi;
    eax &= 0xffff8410u;

    uint32_t ax = (eax & 0xffffu) + 0x3df0u;
    ax &= 0xffffu;
    ax = (ax >> 5) | ((ax & 0x8000u) ? 0xf800u : 0u);
    eax = (eax & 0xffff0000u) | ax;
    eax &= 0x0000fbffu;
    eax += 0x200u;
    eax ^= 0x3efu;

    edi = eax;
    eax |= ecx;
    edi |= edx;
    eax -= edi;
    *pOut = (uint16_t)eax;
}
