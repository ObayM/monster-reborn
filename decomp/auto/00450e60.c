#include "../decomp.h"

/* constructor-like setup; optionally frees/deletes the object when flag bit 0 is set */
GAME_FN(0x450e60, THISCALL, uint32_t, sub_450e60, (void *self, uint32_t flags)) {
    CALL_THIS(0x450e80, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
