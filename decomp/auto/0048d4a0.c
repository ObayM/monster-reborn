#include "../decomp.h"

/* constructs the object, frees it if the low flag bit is set, and returns its address */
GAME_FN(0x48d4a0, THISCALL, uint32_t, sub_48d4a0, (void *self, uint32_t flags)) {
    CALL_THIS(0x48d4c0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
