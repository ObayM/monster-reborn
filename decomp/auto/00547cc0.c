#include "../types/pad.h"

/* stores the device number, then reinitializes the pad */
GAME_FN(0x547cc0, THISCALL, uint32_t, Joystick_SetDevice, (Joystick *self, uint32_t device)) {
    self->device = device;
    CALL(Duel_CanViewAll);
    return CALL(Joystick_Init, self);
}
