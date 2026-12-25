#include "../types/pixel.h"

/* blends src into dst through the multiply and alpha tables unless src matches the key color; returns dst */
GAME_FN(0x4ed530, THISCALL, uint32_t, Keyed24_MixTwoAlphas, (KeyedLevels *self, uint8_t *dst, uint32_t *src)) {
    uint32_t diff = *src ^ self->key;
    if ((diff & 0xffffffu) == 0) return diff;

    const uint8_t *srcBytes = (const uint8_t *)src;
    uint32_t mulKey = (uint32_t)Pixel_MulTable[srcBytes[3] * 0x100u + self->level] * 0x100u;
    uint32_t alphaKey = (uint32_t)Pixel_AlphaTable[self->level2] * 0x100u;

    uint8_t mixed1 = Pixel_MulTable[srcBytes[1] + mulKey] + Pixel_MulTable[dst[1] + alphaKey];
    uint8_t mixed0 = Pixel_MulTable[dst[0] + alphaKey] + Pixel_MulTable[srcBytes[0] + mulKey];
    uint8_t mixed2 = Pixel_MulTable[srcBytes[2] + mulKey] + Pixel_MulTable[dst[2] + alphaKey];

    dst[1] = mixed1;
    dst[2] = mixed2;
    dst[0] = mixed0;
    return (uint32_t)dst;
}
