#include "../types/pad.h"

GAME_FN(0x547bc0, THISCALL, uint8_t, Joystick_IsReady, (Joystick *self)) {
    return self->ready;
}
