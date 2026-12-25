#include "../types/pad.h"

/* destructor: set vtable, call helper, then base destructor-style call */
GAME_FN(0x547c50, THISCALL, uint32_t, Joystick_Destruct, (Joystick *self)) {
    self->buttons.vtbl = ADDR(Joystick_Vtable);
    CALL(Duel_CanViewAll);
    return CALL(PadDevice_Destruct, self);
}
