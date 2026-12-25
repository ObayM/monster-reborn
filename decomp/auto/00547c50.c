#include "../decomp.h"

/* destructor: set vtable, call helper, then base destructor-style call */
GAME_FN(0x547c50, THISCALL, uint32_t, Joystick_Destruct, (uint32_t *self)) {
    *self = ADDR(Joystick_Vtable);
    CALL(Duel_CanViewAll);
    return CALL(PadDevice_Destruct, self);
}
