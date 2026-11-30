#include "../decomp.h"

/* constructor initializing vtable and member fields */
GAME_FN(0x564f60, THISCALL, void *, sub_564f60, (void *self)) {
    FIELD(uint32_t, self, 0x0) = 0x5dcdc8;
    FIELD(uint32_t, self, 0x8) = 0xffffffff;
    FIELD(uint8_t, self, 0x4) = 0;
    FIELD(uint8_t, self, 0x5) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    return self;
}
