#include "../decomp.h"

/* computes a count based on the value at offset 0x14, clamped to a minimum of 32 */
GAME_FN(0x416b80, THISCALL, int32_t, BustUpReaction_GetStepTime, (uint8_t *self)) {
    int32_t value = (int32_t)CALL(Audio_GetEffectLength, (uint32_t)FIELD(uint32_t, self, 0x14));
    value = value / 0x21;
    if (value < 1) {
        value = 0x20;
    }
    return value;
}
