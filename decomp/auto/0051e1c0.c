#include "../decomp.h"

/* blends one 16-bit pixel through two indexed palette tables unless its low word matches the object's key */
GAME_FN(0x51e1c0, FASTCALL, void, Tinted565_AddKeyed, (uint8_t *self, uint32_t edx_unused, uint16_t *out, uint32_t *in))
{
    if (*(uint16_t *)in == FIELD(uint16_t, self, 4))
        return;

    uint32_t src = *(uint32_t *)in;
    uint32_t level = (uint32_t)*self << 8;
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t blue = mulTable[level + ((src >> 8) & 0xf8u)] & 0xf8u;
    uint32_t green = mulTable[level + ((src >> 3) & 0xfcu)] & 0xfcu;

    uint32_t packed = ((blue << 5) | green) << 3;
    packed |= mulTable[level + ((src & 0x1fu) << 3)] >> 3;

    uint32_t nibble = (src >> 16) & 0xfu;
    uint16_t faded = ((const uint16_t *)0x62ee04u)[(nibble << 16) + packed];
    uint16_t dst = *out;

    uint32_t sum = ((uint32_t)(faded ^ dst) >> 1) & 0x7befu;
    sum += (uint32_t)(faded & dst);
    sum &= 0x8410u;
    sum = (sum + 0x3df0u) & 0xffffu;

    if (sum & 0x8000u)
        sum = (sum >> 5) | 0xf800u;
    else
        sum >>= 5;

    sum &= 0xfbffu;
    sum += 0x200u;
    sum ^= 0x3efu;

    *out = (uint16_t)(((uint32_t)faded - sum + (uint32_t)dst) | sum);
}
