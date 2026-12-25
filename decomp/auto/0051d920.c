#include "../decomp.h"

/* adds the table-faded source pixel to dst, skipped when src equals this's key colour */
GAME_FN(0x51d920, THISCALL, void, Keyed565_AddFaded, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    if (*src == *self)
        return;

    uint32_t dst_pixel = *dst;
    uint32_t alpha = (uint32_t)((uint8_t *)src)[2] & 0xf;
    uint32_t idx = (alpha << 16) + *src;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + idx * 2);

    uint32_t carry = ((((faded ^ dst_pixel) >> 1) & 0x7bef) + (faded & dst_pixel)) & 0x8410;
    uint16_t ax = (uint16_t)(carry + 0x3df0);
    uint32_t v = ((int16_t)ax >> 5) & 0xfbff;
    v = ((v + 0x200) ^ 0x3ef) & 0xffff;
    *dst = (uint16_t)(((faded - v + dst_pixel) | v) & 0xffff);
}
