#include "../types/mouse.h"

GAME_FN(0x54b300, THISCALL, uint32_t, MouseState_IsLocked, (MouseState *self)) {
    return self->locked_for != 0;
}
