#include "../decomp.h"

/* advances a counter by 8 and records whether it is still below 0x144 */
GAME_FN(0x453540, THISCALL, uint32_t, ShuffleEffect_Update, (uint8_t *self)) {
    int32_t v = FIELD(int32_t, self, 0x14) + 8;
    FIELD(int32_t, self, 0x14) = v;
    FIELD(uint8_t, self, 0x4) = (uint8_t)(v < 0x144);
    return ((uint32_t)v & 0xffffff00u) | (uint32_t)(v < 0x144 ? 1 : 0);
}
