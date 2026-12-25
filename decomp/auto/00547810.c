#include "../types/pad.h"

/* constructor: calls base ctor, sets vtable and default fields */
GAME_FN(0x547810, THISCALL, uint32_t, Pad_Construct, (Pad *self)) {
    CALL(Buttons_Construct, &self->buttons);
    self->owns = 0;
    self->impl = NULL;
    self->buttons.vtbl = ADDR(Pad_Vtable);
    self->button_count = 2;
    self->device = 2;
    return (uint32_t)self;
}
