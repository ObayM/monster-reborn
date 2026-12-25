#include "../decomp.h"

/* sets cursor position fields on the object and forwards the coordinates */
GAME_FN(0x54b180, THISCALL, uint32_t, MouseState_SetPos, (void *self, int32_t x, int32_t y)) {
    FIELD(int32_t, self, 0x14) = x;
    FIELD(int32_t, self, 0x18) = y;
    return CALL(Mouse_SetCursorPos, x, y);
}
