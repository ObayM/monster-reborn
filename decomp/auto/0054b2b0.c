#include "../decomp.h"

/* returns 1 if byte at 0x6 is set, byte at 0xc is clear and dword at 0x1c is zero */
GAME_FN(0x54b2b0, THISCALL, uint32_t, MouseState_IsRightReleased, (void *self)) {
    if (FIELD(uint8_t, self, 0x6) != 0 && FIELD(uint8_t, self, 0xc) == 0 && FIELD(uint32_t, self, 0x1c) == 0) {
        return 1;
    }
    return 0;
}
