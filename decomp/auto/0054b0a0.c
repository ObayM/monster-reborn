#include "../decomp.h"

/* constructor: runs base constructor, installs vtable, zeroes fields */
GAME_FN(0x54b0a0, THISCALL, uint32_t, sub_54b0a0, (uint32_t *self)) {
    CALL_THIS(0x54adc0, self);
    FIELD(uint32_t, self, 0x00) = 0x5dca78;
    FIELD(uint8_t, self, 0x0c) = 0;
    FIELD(uint8_t, self, 0x0d) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x1c) = 2;
    return (uint32_t)self;
}
