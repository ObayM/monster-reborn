#include "../decomp.h"

/* mixes a pixel against a pattern through a byte level table and two word lookup tables */
GAME_FN(0x4ed600, THISCALL, void, Pixel565_MixPattern, (void *self, uint16_t *out, uint16_t *in, uint32_t p3, uint32_t p4)) {
    const uint8_t *levelTable = *(const uint8_t **)self;
    uint8_t product = levelTable[((p4 & 0xf) << 4) + (p3 & 0xf)];
    uint32_t t = (Pixel_MulTable[(((uint32_t)product << 4) + ((const uint8_t *)in)[2]) << 4] & 0xf0) << 12;
    uint32_t outIndex = (t ^ 0xf0000u) + *out;
    uint32_t inIndex = *in + t;
    uint16_t fromOut = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + outIndex * 2);
    uint16_t fromIn = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale565) + inIndex * 2);
    *out = (uint16_t)(fromOut + fromIn);
}
