#include "../decomp.h"

GAME_FN(0x547bc0, THISCALL, uint8_t, Joystick_IsReady, (uint8_t *self)) {
    return self[0x208];
}
