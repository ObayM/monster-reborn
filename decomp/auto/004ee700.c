#include "../decomp.h"

/* Averages two packed pairs of 565 pixels, channel by channel */
GAME_FN(0x4ee700, THISCALL, void, PixelPair565_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t pixels = *self;
    uint32_t blended = *other;

    uint32_t round = ((((pixels ^ blended) >> 1) & 0x7bef7bef) + (pixels & blended)) & 0x84108410;
    round = (uint32_t)((int32_t)(round + 0x3df7bdf0) >> 5);
    round &= 0xfbff7bff;
    round = (round + 0x2004200) ^ 0x3ef7bef;
    *self = ((blended - round) + pixels) | round;
}
