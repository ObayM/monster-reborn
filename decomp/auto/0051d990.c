#include "../decomp.h"

/* adds the table-faded 555 source pixel to dst, skipped when src equals this's key colour */
GAME_FN(0x51d990, THISCALL, void, Keyed555_AddFaded, (uint16_t *self, uint16_t *dst, const uint16_t *src)) {
    if (*src == *self)
        return;

    uint32_t alpha = (uint32_t)((const uint8_t *)src)[2] & 0xf;
    uint32_t idx = (alpha << 16) + *src;
    uint32_t dst_pixel = *dst;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale555) + idx * 2);

    uint32_t diff = (faded ^ dst_pixel) & 0x7bde;
    uint32_t common = faded & dst_pixel;
    uint32_t carry = (diff + common * 2) >> 5;
    carry &= 0x421;
    carry = (carry + 0x3def) ^ 0x3def;

    *dst = (uint16_t)((faded - carry + dst_pixel) | carry);
}
