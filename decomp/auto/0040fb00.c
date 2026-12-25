#include "../types/game_mouse.h"

/* left button released this frame, unless the press was already consumed */
GAME_FN(0x40fb00, THISCALL, uint32_t, GameMouse_IsReleased2, (GameMouse *self)) {
    if (self->consumed)
        return 0;
    return (uint8_t)CALL(MouseState_IsLeftReleased, self) != 0;
}
