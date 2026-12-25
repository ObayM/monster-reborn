#include "../types/pad.h"

/* constructor: base init, sets vtable and two fields, then calls an init helper */
GAME_FN(0x547bf0, THISCALL, void *, Joystick_Construct, (Joystick *self, uint32_t device, uint32_t button_count)) {
    CALL(PadDevice_Construct, self);
    self->device = device;
    self->buttons.vtbl = ADDR(Joystick_Vtable);
    self->button_count = button_count;
    CALL(Joystick_Init, self);
    return self;
}
