#include "../decomp.h"

/* returns 1 if flag at +7 is set, flag at +0xd is clear, and field at +0x1c is zero */
GAME_FN(0x54b2d0, THISCALL, uint32_t, MouseState_IsLeftReleased, (uint8_t *self)) {
    if (self[7] != 0 && self[0xd] == 0 && FIELD(uint32_t, self, 0x1c) == 0) {
        return 1;
    }
    return 0;
}
