#include "../decomp.h"

/* resets the object's vtable and tail-calls its common/base destructor */
GAME_FN(0x43a590, THISCALL, uint32_t, Popup_Destruct, (uint32_t *self)) {
    *self = ADDR(Popup_Vtable);
    guest_shift(4);
    return CALL(ScreenObject_Destruct, self);
}
