#include "../decomp.h"

/* blends a pixel toward the other one's alpha, byte by byte, through the multiplier and delta tables */
GAME_FN(0x4ed810, THISCALL, uint32_t, Pixel32_MixOwnAlpha, (uint8_t *self, uint8_t *other, uint32_t index)) {
    uint32_t offset = Pixel_MulTable[((uint32_t)other[3] << 8) + index] << 9;

    uint8_t blue = self[2];
    uint8_t blueDelta = Pixel_DiffTable[offset + (uint32_t)other[2] - blue];
    uint8_t green = self[1];
    self[2] = blue + blueDelta;

    uint8_t greenDelta = Pixel_DiffTable[offset + (uint32_t)other[1] - green];
    uint8_t red = self[0];
    self[1] = green + greenDelta;

    uint8_t redDelta = Pixel_DiffTable[offset + (uint32_t)other[0] - red];
    self[3] = 0;
    self[0] = red + redDelta;

    return (uint32_t)(uintptr_t)self;
}
