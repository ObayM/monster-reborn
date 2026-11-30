#include "../decomp.h"

/* constructor: calls base ctor, sets vtable and default fields */
GAME_FN(0x547810, THISCALL, uint32_t, sub_547810_547810, (uint8_t *self)) {
    CALL_THIS(0x548f70, self);
    FIELD(uint8_t, self, 0x210) = 0;
    FIELD(uint32_t, self, 0x214) = 0;
    FIELD(uint32_t, self, 0) = 0x5dc914;
    FIELD(uint32_t, self, 0x208) = 2;
    FIELD(uint32_t, self, 0x20c) = 2;
    return (uint32_t)self;
}
