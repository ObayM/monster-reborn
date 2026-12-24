#include "../decomp.h"

/* calls a base initializer, then optionally frees the object, and returns the object pointer */
GAME_FN(0x48c380, THISCALL, uint32_t, sub_48c380, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x484a40, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
