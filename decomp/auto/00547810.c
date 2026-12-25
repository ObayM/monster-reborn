#include "../decomp.h"

/* constructor: calls base ctor, sets vtable and default fields */
GAME_FN(0x547810, THISCALL, uint32_t, Pad_Construct, (uint8_t *self)) {
    CALL(Buttons_Construct, self);
    FIELD(uint8_t, self, 0x210) = 0;
    FIELD(uint32_t, self, 0x214) = 0;
    FIELD(uint32_t, self, 0) = STR(0x5dc914, "`xT");
    FIELD(uint32_t, self, 0x208) = 2;
    FIELD(uint32_t, self, 0x20c) = 2;
    return (uint32_t)self;
}
