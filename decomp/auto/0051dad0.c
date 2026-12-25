#include "../decomp.h"

/* tints the source pixel by this's level, fades it by its alpha nibble and adds it to dst */
GAME_FN(0x51dad0, THISCALL, uint32_t, Tinted565_Add, (uint8_t *self, uint16_t *dst, uint32_t *src)) {
    uint32_t src_pixel = *src;
    uint32_t row = (uint32_t)*self << 8;

    /* the tinted 565 colour: each channel scaled through the multiply table */
    uint32_t tinted = (uint32_t)(Pixel_MulTable[row + ((src_pixel >> 8) & 0xf8)] & 0xf8) << 5
                    | (Pixel_MulTable[row + ((src_pixel >> 3) & 0xfc)] & 0xfc);
    tinted = (tinted << 3) | (Pixel_MulTable[row + (((src_pixel & 0xff) << 3) & 0xff)] >> 3);

    uint32_t alpha = (src_pixel >> 16) & 0xf;
    uint32_t idx = (alpha << 16) | (tinted & 0xffff);
    uint32_t faded = (alpha << 16) | GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + idx * 2);

    uint32_t dst_pixel = *dst;
    uint32_t carry = ((((faded ^ dst_pixel) >> 1) & 0x7bef) + (faded & dst_pixel)) & 0xffff8410;
    uint16_t ax = (uint16_t)carry;
    ax = (uint16_t)(ax + 0x3df0);
    ax = (uint16_t)((ax >> 5) | ((ax & 0x8000) ? 0xf800 : 0));
    uint32_t v = ((ax & 0xfbff) + 0x200) ^ 0x3ef;

    uint32_t out = (faded - v + dst_pixel) | v;
    *dst = (uint16_t)out;
    return v;
}
