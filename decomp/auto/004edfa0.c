#include "../decomp.h"

/* Blends the destination pixel with the source, each side weighted through Pixel_MulTable by its own alpha, then sets alpha to 255. */
GAME_FN(0x4edfa0, THISCALL, uint32_t, Pixel32_MixBothAlphas, (uint8_t *self, const uint8_t *src, uint32_t src_level, uint32_t dst_level)) {
    uint32_t src_index = (uint32_t)Pixel_MulTable[(src[3] << 8) + src_level] << 8;
    uint32_t dst_index = (uint32_t)Pixel_MulTable[(self[3] << 8) + dst_level] << 8;

    self[2] = Pixel_MulTable[src[2] + src_index] + Pixel_MulTable[self[2] + dst_index];
    self[1] = Pixel_MulTable[src[1] + src_index] + Pixel_MulTable[self[1] + dst_index];
    self[0] = Pixel_MulTable[src[0] + src_index] + Pixel_MulTable[self[0] + dst_index];
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}
