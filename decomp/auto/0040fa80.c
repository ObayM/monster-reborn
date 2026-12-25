#include "../types/game_mouse.h"

/* right button pressed this frame, unless the press was already consumed */
GAME_FN(0x40fa80, THISCALL, uint32_t, GameMouse_IsPressed1, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsRightClicked, self) != 0;
}
