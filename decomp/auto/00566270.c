#include "../decomp.h"

/* constructor: sets up an array of 0x10 elements of size 0x58, installs vtable, runs two init helpers */
GAME_FN(0x566270, THISCALL, uint32_t, sub_566270, (uint32_t self)) {
    CALL_STD(0x5c3e67, self + 0x48, 0x10, 0x58, 0x44c710, 0x4941c0);
    FIELD(uint32_t, self, 0) = 0x5dcdf8;
    CALL_THIS(0x566320, self);
    CALL_THIS(0x566390, self);
    FIELD(uint8_t, self, 0x5c8) = 0;
    return self;
}
