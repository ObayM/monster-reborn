#include "../decomp.h"

/* returns whether the field at offset 0x1c is nonzero */
GAME_FN(0x54b300, THISCALL, uint32_t, MouseState_IsLocked, (uint8_t *self)) {
    return FIELD(uint32_t, self, 0x1c) != 0;
}
