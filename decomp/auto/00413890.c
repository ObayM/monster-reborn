#include "../decomp.h"

/* constructor: calls base init, clears fields, sets vtable; byte at 0x5c gets the high byte of `this` (leftover from push ecx) */
GAME_FN(0x413890, THISCALL, uint32_t, sub_413890, (uint32_t self)) {
    CALL_THIS(0x549520, self);
    FIELD(uint8_t, self, 0x5c) = (uint8_t)(self >> 24);
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x68) = 0;
    FIELD(uint8_t, self, 0x6c) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x70) = 0;
    FIELD(uint32_t, self, 0) = 0x5da4b0;
    return self;
}
