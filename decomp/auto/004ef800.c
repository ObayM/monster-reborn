#include "../decomp.h"

/* mixes a 16-bit word using a table lookup derived from a packed 16-bit parameter */
GAME_FN(0x4ef800, THISCALL, uint32_t, Pixel565_AddFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t nibble = ((uint8_t *)param)[2] & 0xfU;
    uint32_t index = (nibble << 16) + (uint32_t)param[0];
    uint32_t v = *(const uint16_t *)(0x62ee04U + index * 2U);
    uint32_t a = self[0];

    uint32_t t = ((v ^ a) >> 1) & 0x7befU;
    t = (t + (v & a)) & 0x8410U;
    t = (t + 0x3df0U) & 0xffffU;

    uint32_t shifted = t >> 5;
    if (t & 0x8000U) {
        shifted |= 0xf800U;
    }
    shifted &= 0xfbffU;

    uint32_t w = (shifted + 0x200U) ^ 0x3efU;
    uint32_t res = (v - w + a) & 0xffffU;
    res |= w;

    self[0] = (uint16_t)res;
    return (uint32_t)self;
}
