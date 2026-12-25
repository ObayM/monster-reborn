#include "../decomp.h"

/* Combines two 16-bit pixels through byte-indexed lookup tables and stores the 16-bit sum in the first. */
GAME_FN(0x4ed2d0, THISCALL, uint32_t, Pixel565_MixTwoAlphas, (void *self, void *dst, void *src)) {
    uint32_t level1 = FIELD(uint32_t, self, 0) << 4;
    uint32_t level2 = FIELD(uint32_t, self, 4) << 8;
    uint8_t src_byte = FIELD(uint8_t, src, 2);
    uint16_t src_word = FIELD(uint16_t, src, 0);
    uint16_t dst_word = FIELD(uint16_t, dst, 0);

    uint32_t mixed_src = (Pixel_MulTable[(src_byte + level1) << 4] & 0xf0) << 12;
    uint32_t mixed_dst = (Pixel_MulTable[0xf0 + level2] & 0xf0) << 12;

    uint16_t sum = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + (mixed_src + src_word) * 2);
    sum += *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + (mixed_dst + dst_word) * 2);
    FIELD(uint16_t, dst, 0) = sum;
    return (uint32_t)(uintptr_t)dst;
}
