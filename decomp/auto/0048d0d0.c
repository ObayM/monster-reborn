#include "../decomp.h"

/* constructor: initializes base via sub_45cf80(2), sets vtable and two zero flags */
GAME_FN(0x48d0d0, THISCALL, void *, sub_48d0d0_48d0d0, (void *self)) {
    (void)CALL_THIS(0x45cf80, self, 2);
    FIELD(uint32_t, self, 0x00) = 0x5dbdc4;
    FIELD(uint8_t, self, 0x11) = 0;
    FIELD(uint8_t, self, 0x10) = 0;
    return self;
}
