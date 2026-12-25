#include "../decomp.h"

/* mixes a 16-bit word using a table lookup derived from a packed 16-bit parameter */
GAME_FN(0x4ef800, THISCALL, uint32_t, Pixel565_AddFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t index = (((uint32_t)((uint8_t *)param)[2] & 0xf) << 16) + (uint32_t)param[0];
    uint32_t lookup = *(const uint16_t *)(ADDR(Pixel_Scale565) + index * 2);
    uint32_t current = self[0];

    uint32_t v = ((lookup ^ current) >> 1) & 0x7bef;
    v = (v + (lookup & current)) & 0x8410;
    v = (v + 0x3df0) & 0xffff;

    uint32_t shifted = v >> 5;
    if (v & 0x8000) {
        shifted |= 0xf800;
    }
    shifted &= 0xfbff;

    uint32_t w = (shifted + 0x200) ^ 0x3ef;
    uint32_t result = (lookup - w + current) & 0xffff;
    result |= w;

    self[0] = (uint16_t)result;
    return (uint32_t)self;
}
