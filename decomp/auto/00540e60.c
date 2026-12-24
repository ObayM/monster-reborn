#include "../decomp.h"

/* calls the base cleanup, then frees the object if the low flag bit is set; returns self */
GAME_FN(0x540e60, THISCALL, uint32_t, sub_540e60_540e60, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x540e80, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
