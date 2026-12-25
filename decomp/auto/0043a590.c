#include "../types/popup.h"

/* sets the vtable back to the base one and tail-calls the screen object destructor */
GAME_FN(0x43a590, THISCALL, uint32_t, Popup_Destruct, (Popup *self)) {
    self->vtbl = ADDR(Popup_Vtable);
    guest_shift(4);
    return CALL(ScreenObject_Destruct, self);
}
