#include "../decomp.h"

/* Combines two 16-bit values through byte-indexed lookup tables and stores the 16-bit sum. */
GAME_FN(0x4ed2d0, THISCALL, uint32_t, Pixel565_MixTwoAlphas, (void *self, void *arg1, void *arg2)) {
    uint32_t edx = (uint32_t)FIELD(uint8_t, arg2, 2);
    uint32_t esi = FIELD(uint32_t, self, 0) << 4;
    uint32_t word2 = FIELD(uint16_t, arg2, 0);
    edx = (edx + esi) << 4;
    uint32_t eax = FIELD(uint32_t, self, 4) << 8;

    uint32_t t1 = (uint32_t)*(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + edx);
    uint32_t t2 = (uint32_t)*(const uint8_t *)(uintptr_t)(0x00a2eef4u + eax);

    edx = ((t1 & 0xf0u) << 12) + word2;
    uint32_t word1 = FIELD(uint16_t, arg1, 0);
    uint32_t ecx = ((t2 & 0xf0u) << 12) + word1;

    uint16_t dx = *(const uint16_t *)(uintptr_t)(0x0062ee04u + edx * 2u);
    dx = (uint16_t)(dx + *(const uint16_t *)(uintptr_t)(0x0062ee04u + ecx * 2u));
    FIELD(uint16_t, arg1, 0) = dx;
    return (uint32_t)(uintptr_t)arg1;
}
