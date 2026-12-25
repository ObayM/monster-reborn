#include "../types/mouse.h"

GAME_FN(0x54b1a0, THISCALL, uint8_t, MouseState_IsLeftDown, (MouseState *self)) {
    return self->left_now;
}
