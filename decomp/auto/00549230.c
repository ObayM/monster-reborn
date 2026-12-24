#include "../decomp.h"

/* destructor-like: sets vtable, unregisters self from two global objects, then calls base init */
GAME_FN(0x549230, THISCALL, uint32_t, sub_549230, (uint32_t *self)) {
    uint32_t r;
    *self = 0x5dc9cc;
    r = CALL_CDECL(0x494470);
    if (r != 0) {
        CALL_THIS(0x5493f0, r + 0x1c8, self);
    }
    r = CALL_CDECL(0x494620);
    if (r != 0) {
        CALL_THIS(0x5493f0, r + 0x48, self);
    }
    return CALL_THIS(0x549050, self);
}
