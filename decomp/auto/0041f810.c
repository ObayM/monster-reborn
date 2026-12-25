#include "../decomp.h"

/* checks whether the object is active and not in its idle/default state */
GAME_FN(0x41f810, THISCALL, uint32_t, ChainMark_IsAnimating, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 0x04) != 0 &&
        (FIELD(uint8_t, self, 0x18) != 0 || FIELD(uint32_t, self, 0x10) != 0x80)) {
        return 1;
    }
    return 0;
}
