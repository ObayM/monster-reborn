#include "../decomp.h"

/* constructor: base init, clears fields, sets vtable, stores this in global singleton pointer */
GAME_FN(0x410060, THISCALL, uint32_t, sub_410060, (uint32_t self)) {
    CALL_THIS(0x540e20, self);
    FIELD(uint8_t, self, 0x30) = 0;
    FIELD(uint8_t, self, 0x31) = 0;
    FIELD(uint8_t, self, 0x34) = (uint8_t)(self >> 24);
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = 0x5da608;
    GAME_VAR(uint32_t, 0x5f33fc) = self;
    return self;
}
