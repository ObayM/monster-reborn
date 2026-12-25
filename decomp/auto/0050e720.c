#include "../pixels.h"

/* Scales the low three bytes of the source by its fourth byte, then subtracts from the three bytes of *self */
GAME_FN(0x50e720, THISCALL, uint32_t, Pixel32_SubFadedBgr, (uint8_t *self, uint32_t *encoded)) {
    uint32_t packed = *encoded;
    uint32_t base = (packed >> 24) << 8;
    uint32_t sub2 = TAB8(MUL_TABLE, base + (packed >> 16 & 0xff));
    uint32_t sub1 = TAB8(MUL_TABLE, base + (packed >> 8 & 0xff));
    uint32_t sub0 = TAB8(MUL_TABLE, base + (packed & 0xff));

    uint32_t out0 = (uint32_t)self[0] - sub2;
    if ((uint16_t)out0 > 0xff) out0 = 0;
    uint32_t out1 = (uint32_t)self[1] - sub1;
    if ((uint16_t)out1 > 0xff) out1 = 0;
    uint32_t out2 = (uint32_t)self[2] - sub0;
    if ((uint16_t)out2 > 0xff) out2 = 0;

    self[0] = (uint8_t)out0;
    self[1] = (uint8_t)out1;
    self[2] = (uint8_t)out2;
    self[3] = 0;
    return (uint32_t)self;
}
