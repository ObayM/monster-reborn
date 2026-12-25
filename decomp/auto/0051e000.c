#include "../decomp.h"

/* blends one palette/color-table lookup into a 16-bit accumulator using a 16-bit color blend */
GAME_FN(0x51e000, THISCALL, uint32_t, Tinted555_Sub, (uint8_t *self, uint16_t *acc, uint32_t *color)) {
    uint32_t base = (uint32_t)*self << 8;
    uint32_t u = *color;

    uint8_t t1 = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + ((u >> 7) & 0xf8u)) & 0xf8u;
    uint8_t t2 = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + ((u >> 2) & 0xf8u)) & 0xf8u;
    uint8_t t3 = *(const uint8_t *)(ADDR(Pixel_MulTable) + base + (((u & 0xffu) << 3) & 0xffu));

    uint32_t comb = ((uint32_t)t1 << 5) | (uint32_t)t2;
    comb = (comb << 2) | (uint32_t)(t3 >> 3);

    uint32_t nibble = (u >> 16) & 0xfu;
    uint32_t idx = (nibble << 16) + (comb & 0xffffu);
    uint32_t tableval = *(const uint16_t *)(0x0082ee04u + idx * 2u);
    uint32_t ecx = (nibble << 16) | tableval;

    uint32_t pv = *acc;
    uint32_t eax = ~pv;
    uint32_t edi = eax & ecx;
    eax = (eax ^ ecx) & 0x7bdeu;
    eax = (eax + edi * 2u) >> 5;
    eax &= 0x421u;
    eax = (eax + 0x3defu) ^ 0x3defu;

    edi = eax | ecx;
    eax = (eax | pv) - edi;
    *acc = (uint16_t)eax;
    return eax;
}
