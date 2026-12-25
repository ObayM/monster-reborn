#include "../types/mouse.h"

/* stores the cursor position and moves the real cursor too */
GAME_FN(0x54b180, THISCALL, uint32_t, MouseState_SetPos, (MouseState *self, int32_t x, int32_t y)) {
    self->x = x;
    self->y = y;
    return CALL(Mouse_SetCursorPos, x, y);
}
