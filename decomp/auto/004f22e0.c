#include "../decomp.h"

/* Combines a 15-bit color with an indexed palette color and stores the result back. */
GAME_FN(0x4f22e0, THISCALL, uint32_t, Color15_Combine_4f22e0, (uint16_t *dst, uint8_t *src)) {
    uint16_t old = *dst;
    uint16_t idx = *(uint16_t *)src;
    uint32_t index = ((uint32_t)(src[2] & 0x0f) << 16) + (uint32_t)idx;
    uint16_t table = ((const uint16_t *)0x82ee04)[index];

    uint32_t not_old = ~(uint32_t)old;
    uint32_t t = ((not_old ^ (uint32_t)table) & 0x7bdeu)
               + ((not_old & (uint32_t)table) << 1);
    uint32_t w = (t >> 5) & 0x421u;
    w = (w + 0x3defu) ^ 0x3defu;

    *dst = (uint16_t)((w | (uint32_t)old) - (w | (uint32_t)table));
    return (uint32_t)dst;
}
