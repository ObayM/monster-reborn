#include "../types/mouse.h"

GAME_FN(0x54b240, THISCALL, uint32_t, MouseState_IsLeftClicked, (MouseState *self)) {
    return !self->mouse.old_left && self->left_now && self->locked_for == 0;
}
