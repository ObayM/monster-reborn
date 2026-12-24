#include "../decomp.h"

/* constructor: initializes base then conditionally frees the object with flag bit 0 */
GAME_FN(0x484a20, THISCALL, uint32_t, sub_484a20, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4858d0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
