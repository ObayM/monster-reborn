#include "../decomp.h"

GAME_FN(0x43ff80, THISCALL, void *, Popup_Construct, (void *self)) {
    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint32_t, self, 0x0c) = 0x700;
    FIELD(uint32_t, self, 0x14) = 0x100;
    return self;
}
