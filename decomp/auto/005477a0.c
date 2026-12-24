#include "../decomp.h"

/* sets the object's vtable, then destroys it when the low flag bit is set; returns self */
GAME_FN(0x5477a0, THISCALL, uint32_t, sub_5477a0, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x5477c0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
