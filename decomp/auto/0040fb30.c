#include "../types/game_mouse.h"

/* closes out the wheel move: the current position becomes the baseline for the next one */
GAME_FN(0x40fb30, THISCALL, uint32_t, GameMouse_EndWheelMove, (GameMouse *self)) {
    self->last_wheel = self->wheel;
    return (uint32_t)self->wheel;
}
