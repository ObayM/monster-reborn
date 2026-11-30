#include "../decomp.h"

/* destructor-style teardown of an object whose `this` points 4 bytes into the allocation */
GAME_FN(0x493860, THISCALL, uint32_t, sub_493860_493860, (uint32_t *self)) {
    uint32_t base = (uint32_t)self;
    FIELD(uint32_t, self, -4) = 0x5dc0b8;
    FIELD(uint32_t, self, 0) = 0x5dc08c;
    CALL_THIS(GAME_VAR(uint32_t, 0x5dc094), self);
    CALL_CDECL(0x494280);
    CALL_THIS(0x5666b0, (uint8_t *)self + 0x10);
    return CALL_THIS(0x564fa0, ((base - 4) != 0) ? base : 0);
}
