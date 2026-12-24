#include "../decomp.h"

/* calls a base initializer/destructor on this, optionally frees it, returns this */
GAME_FN(0x484800, THISCALL, uint32_t, sub_484800, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x484e00, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
