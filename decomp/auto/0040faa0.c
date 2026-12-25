#include "../types/game_mouse.h"

/* left button pressed this frame, unless the press was already consumed */
GAME_FN(0x40faa0, THISCALL, uint32_t, GameMouse_IsPressed2, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsLeftClicked, self) != 0;
}
