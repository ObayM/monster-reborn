#include "../decomp.h"

/* looks up two 16-bit tables using this->fields and the input word, then stores the 16-bit sum */
GAME_FN(0x4ed340, THISCALL, uint32_t, Pixel555_MixTwoAlphas, (uint32_t *self, uint16_t *out, uint16_t *in)) {
    uint32_t t0 = self[0];
    uint32_t t1 = self[1];

    uint32_t idx = ((uint32_t)((uint8_t *)in)[2] + (t0 << 4)) << 4;
    uint32_t inw = (uint32_t)*in;
    uint32_t b1 = *(uint8_t *)(ADDR(Pixel_MulTable) + idx);
    uint32_t b2 = *(uint8_t *)(0xa2eef4u + (t1 << 8));
    uint32_t outw = (uint32_t)*out;

    uint32_t base1 = ((b1 & 0xf0u) << 12) + inw;
    uint32_t base2 = ((b2 & 0xf0u) << 12) + outw;

    uint16_t v1 = *(uint16_t *)(0x82ee04u + base1 * 2u);
    uint16_t v2 = *(uint16_t *)(0x82ee04u + base2 * 2u);

    *out = (uint16_t)(v1 + v2);
    return (uint32_t)(uintptr_t)out;
}
