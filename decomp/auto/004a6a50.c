#include "../decomp.h"

/* constructor: sets vtable, defaults, and registers the instance in a global */
GAME_FN(0x4a6a50, THISCALL, uint32_t, sub_4a6a50, (uint32_t *self)) {
    self[0] = 0x5dc6c0;
    self[1] = 0;
    self[2] = 0;
    if (CALL_CDECL(0x4955f0) != 0) {
        FIELD(uint8_t, self, 0x14) = 0;
    } else {
        FIELD(uint8_t, self, 0x14) = 1;
    }
    self[3] = 7;
    uint32_t r = CALL_THIS(0x4a6ae0, self);
    GAME_VAR(uint32_t, 0x5eca2c) = r;
    if (r == 0) {
        CALL_CDECL(0x493fe0, self);
    }
    return (uint32_t)self;
}
