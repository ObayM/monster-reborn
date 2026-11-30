#include "../decomp.h"

/* constructor: base init, set vtable, register this with two global objects if present */
GAME_FN(0x5491a0, THISCALL, void *, sub_5491a0, (void *self)) {
    CALL_THIS(0x549010, self);
    FIELD(uint32_t, self, 0) = 0x5dc9cc;
    uint32_t a = CALL_CDECL(0x494470);
    if (a != 0) {
        CALL_THIS(0x5493a0, a + 0x1c8, self);
    }
    uint32_t b = CALL_CDECL(0x494620);
    if (b != 0) {
        CALL_THIS(0x5493a0, b + 0x48, self);
    }
    return self;
}
