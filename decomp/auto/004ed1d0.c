#include "../decomp.h"

/* mixes *in through two 16-bit lookup tables into *out unless *in's first word equals self's */
GAME_FN(0x4ed1d0, THISCALL, void, Keyed555_MixOwnAlpha, (uint8_t *self, uint16_t *out, const uint8_t *in))
{
    uint16_t inVal = *(const uint16_t *)in;
    if (inVal == *(const uint16_t *)self) {
        return;
    }

    uint32_t field4 = FIELD(uint32_t, self, 4);
    uint32_t b = in[2];
    uint32_t idx = (((field4 << 4) + b) << 4);
    uint32_t v = ((uint32_t)((const uint8_t *)0xa2ee04)[idx] & 0xf0u) << 12;

    uint16_t outVal = *out;
    uint32_t i0 = (v ^ 0xf0000u) + (uint32_t)outVal;
    uint32_t i1 = v + (uint32_t)inVal;
    uint16_t res = (uint16_t)(((const uint16_t *)0x82ee04)[i0] + ((const uint16_t *)0x82ee04)[i1]);
    *out = res;
}
