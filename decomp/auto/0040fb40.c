#include "../types/game_mouse.h"

/* swallows the presses of this frame */
GAME_FN(0x40fb40, THISCALL, void, GameMouse_Consume, (GameMouse *self)) {
    self->consumed = 1;
}
