#include "../decomp.h"

/* blends a pixel toward the other one's alpha, byte by byte, through the multiplier and delta tables */
GAME_FN(0x4ed810, THISCALL, uint32_t, Pixel32_MixOwnAlpha, (uint8_t *self, uint8_t *other, uint32_t index)) {
    uint32_t offset = Pixel_MulTable[((uint32_t)other[3] << 8) + index] << 9;

    uint8_t cur2 = self[2];
    uint8_t delta2 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + offset + ((uint32_t)other[2] - (uint32_t)cur2));
    uint8_t cur1 = self[1];
    self[2] = cur2 + delta2;

    uint8_t delta1 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + offset + ((uint32_t)other[1] - (uint32_t)cur1));
    uint8_t cur0 = self[0];
    self[1] = cur1 + delta1;

    uint8_t delta0 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + offset + ((uint32_t)other[0] - (uint32_t)cur0));
    self[3] = 0;
    self[0] = cur0 + delta0;

    return (uint32_t)(uintptr_t)self;
}
