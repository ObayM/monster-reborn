#include "../decomp.h"

/* the two blend levels the MixTwoAlphas routines take as their "this" */
typedef struct MixLevels {
    uint32_t level1;        /* 0x00 */
    uint32_t level2;        /* 0x04 */
} MixLevels;

/* Combines two 16-bit pixels through byte-indexed lookup tables and stores the 16-bit sum in the first. */
GAME_FN(0x4ed2d0, THISCALL, uint32_t, Pixel565_MixTwoAlphas, (MixLevels *levels, void *dst, void *src)) {
    uint8_t *src_bytes = src;
    uint16_t *dst_pixel = dst;

    uint32_t level1 = levels->level1 << 4;
    uint32_t level2 = levels->level2 << 8;
    uint16_t src_word = *(const uint16_t *)src_bytes;
    uint16_t dst_word = *dst_pixel;

    uint32_t mixed_src = (Pixel_MulTable[(src_bytes[2] + level1) << 4] & 0xf0) << 12;
    uint32_t mixed_dst = (Pixel_MulTable[0xf0 + level2] & 0xf0) << 12;

    uint16_t sum = Pixel_Scale565[mixed_src + src_word];
    sum += Pixel_Scale565[mixed_dst + dst_word];
    *dst_pixel = sum;
    return (uint32_t)(uintptr_t)dst;
}
