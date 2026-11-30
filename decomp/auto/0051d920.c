#include "../decomp.h"

/* blends a 16-bit pixel into dst using a lookup-table colour, skipped if the source colour equals this's colour */
GAME_FN(0x51d920, THISCALL, void, sub_51d920_51d920, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    if (*src == *self)
        return;
    uint32_t u1 = *dst;
    uint32_t idx = (((uint32_t)FIELD(uint8_t, src, 2) & 0xf) << 16) + *src;
    uint32_t u2 = GAME_VAR(uint16_t, 0x62ee04 + idx * 2);
    uint32_t t = ((((u2 ^ u1) >> 1) & 0x7bef) + (u2 & u1)) & 0x8410;
    uint16_t ax = (uint16_t)(t + 0x3df0);
    uint32_t v = (uint32_t)(int32_t)((int16_t)ax >> 5) & 0xfbff;
    v = ((v + 0x200) ^ 0x3ef) & 0xffff;
    *dst = (uint16_t)(((u2 - v + u1) | v) & 0xffff);
}
