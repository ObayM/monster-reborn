#include "../decomp.h"

/* constructor: initializes base via ScreenObject_Construct(2), sets vtable and two zero flags */
GAME_FN(0x48d0d0, THISCALL, void *, Spotlight_Construct, (void *self)) {
    (void)CALL(ScreenObject_Construct, self, 2);
    FIELD(uint32_t, self, 0x00) = ADDR(Spotlight_Vtable);
    FIELD(uint8_t, self, 0x11) = 0;
    FIELD(uint8_t, self, 0x10) = 0;
    return self;
}
