#include "../types/game_mouse.h"

/* how far the wheel moved since the last EndWheelMove */
GAME_FN(0x40fb20, THISCALL, int32_t, GameMouse_GetWheelMove, (GameMouse *self)) {
    return self->wheel - self->last_wheel;
}
