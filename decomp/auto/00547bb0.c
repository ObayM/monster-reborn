#include "../types/pad.h"

GAME_FN(0x547bb0, THISCALL, uint32_t, Joystick_GetButtonCount, (Joystick *self)) {
    return self->button_count;
}
