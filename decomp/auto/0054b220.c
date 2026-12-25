#include "../decomp.h"

/* checks that flag at +6 is clear, flag at +0xc is set, and field at +0x1c is zero */
GAME_FN(0x54b220, THISCALL, uint32_t, MouseState_IsRightClicked, (uint8_t *self)) {
    if (self[6] == 0 && self[0xc] != 0 && FIELD(uint32_t, self, 0x1c) == 0) {
        return 1;
    }
    return 0;
}
