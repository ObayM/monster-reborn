#include "../types/game_mouse.h"

/* right button released this frame, unless the press was already consumed */
GAME_FN(0x40fae0, THISCALL, uint32_t, GameMouse_IsReleased1, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsRightReleased, self) != 0;
}
