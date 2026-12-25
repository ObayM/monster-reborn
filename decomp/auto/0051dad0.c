#include "../decomp.h"

/* mixes an indexed palette/table value with a 16-bit pixel value */
GAME_FN(0x51dad0, THISCALL, uint32_t, Tinted565_Add, (uint8_t *self, uint16_t *param_2, uint32_t *param_3)) {
    uint32_t u32 = *param_3;
    uint32_t base = ((uint32_t)*self) << 8;

    uint32_t off1 = (u32 >> 8) & 0xf8u;
    uint8_t t1 = *((uint8_t *)(ADDR(Pixel_MulTable) + base + off1));
    uint32_t v1 = (uint32_t)(t1 & 0xf8u);

    uint32_t off2 = (u32 >> 3) & 0xfcu;
    uint8_t t2 = *((uint8_t *)(ADDR(Pixel_MulTable) + base + off2));
    uint32_t v2 = (uint32_t)(t2 & 0xfcu);

    uint32_t idx = (v1 << 5) | v2;

    uint32_t off3 = ((u32 & 0xffu) << 3) & 0xffu;
    uint8_t t3 = *((uint8_t *)(ADDR(Pixel_MulTable) + base + off3));
    idx = (idx << 3) | (uint32_t)(t3 >> 3);

    uint32_t nib = (u32 >> 16) & 0xfu;
    uint32_t table_index = (nib << 16) | (idx & 0xffffu);
    uint16_t tableword = *((uint16_t *)(0x62ee04u + table_index * 2u));
    uint32_t ecx = (table_index & 0xffff0000u) | (uint32_t)tableword;

    uint16_t u1 = *param_2;
    uint32_t edx = (uint32_t)u1;
    uint32_t eax = ecx;
    uint32_t edi = ecx;

    eax ^= edx;
    edi &= edx;
    eax >>= 1;
    eax &= 0x7befu;
    eax += edi;
    eax &= 0xffff8410u;

    uint16_t ax = (uint16_t)eax;
    ax = (uint16_t)(ax + 0x3df0u);
    ax = (uint16_t)((ax >> 5) | ((ax & 0x8000u) ? 0xf800u : 0u));

    eax = (uint32_t)ax;
    eax &= 0xfbffu;
    eax += 0x200u;
    eax ^= 0x3efu;
    uint32_t u4 = eax;

    uint32_t out = ecx;
    out -= u4;
    out += edx;
    out |= u4;
    *param_2 = (uint16_t)out;

    return u4;
}
