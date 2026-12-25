#include "../decomp.h"

/* constructor: base init, sets vtable and two fields, then calls an init helper */
GAME_FN(0x547bf0, THISCALL, void *, Joystick_Construct, (void *self, uint32_t a, uint32_t b)) {
    CALL(PadDevice_Construct, self);
    FIELD(uint32_t, self, 0x224) = a;
    FIELD(uint32_t, self, 0) = ADDR(Joystick_Vtable);
    FIELD(uint32_t, self, 0x210) = b;
    CALL(Joystick_Init, self);
    return self;
}
