#include "../decomp.h"

/* constructor: zero-initialises an object and sets its vtable; byte at 0x14 gets the top byte of `this` (uninitialised-stack quirk reproduced) */
GAME_FN(0x540e20, THISCALL, uint32_t, GameFile_Construct, (uint32_t self)) {
    FIELD(uint8_t, self, 0x14) = (uint8_t)(self >> 24);
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(GameFile_Vtable);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x24) = 0;
    FIELD(uint8_t, self, 0x25) = 0;
    FIELD(uint8_t, self, 0x26) = 0;
    FIELD(uint8_t, self, 0x27) = 0;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    return self;
}
