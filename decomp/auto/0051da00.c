#include "../decomp.h"

/* adds the table-faded 24-bit source pixel to dst, skipped when src equals this's colour */
GAME_FN(0x51da00, THISCALL, uint32_t, Keyed24_AddFaded, (uint32_t *self, uint32_t *dst, uint32_t *src)) {
    uint32_t src_pixel = *src;
    if (((src_pixel ^ *self) & 0xffffff) == 0)
        return (uint32_t)src;

    /* the table's row is picked by the high byte, and each channel comes back scaled on its own byte */
    uint32_t row = (src_pixel >> 24) << 8;
    uint32_t blended = Pixel_MulTable[row + (src_pixel & 0xff)]
                     | Pixel_MulTable[row + ((src_pixel >> 8) & 0xff)] << 8
                     | Pixel_MulTable[row + ((src_pixel >> 16) & 0xff)] << 16;

    uint32_t dst_pixel = *dst & 0xffffff;
    uint32_t carry = ((blended ^ dst_pixel) & 0xfefefe) + (blended & dst_pixel) * 2;
    carry = (carry >> 8) & 0x010101;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;

    uint32_t result = (blended - carry + dst_pixel) | carry;
    *(uint16_t *)dst = (uint16_t)result;
    result >>= 16;
    ((uint8_t *)dst)[2] = (uint8_t)result;
    return result;
}
