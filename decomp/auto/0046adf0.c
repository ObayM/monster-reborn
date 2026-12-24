#include "../decomp.h"

/* resets two fields and copies two colours/values, then tail-calls the frame update at 0x46ad90 */
GAME_FN(0x46adf0, THISCALL, uint32_t, sub_46adf0, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x20) = 1;
    FIELD(uint8_t, self, 0x84) = 1;
    FIELD(uint32_t, self, 0x60) = FIELD(uint32_t, self, 0x58);
    FIELD(uint32_t, self, 0x5c) = FIELD(uint32_t, self, 0x54);
    return CALL_THIS(0x46ad90, self);
}
