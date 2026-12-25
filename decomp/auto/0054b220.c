#include "../types/mouse.h"

GAME_FN(0x54b220, THISCALL, uint32_t, MouseState_IsRightClicked, (MouseState *self)) {
    return !self->mouse.old_right && self->right_now && self->locked_for == 0;
}
