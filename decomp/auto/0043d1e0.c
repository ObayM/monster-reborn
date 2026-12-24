#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free if flag bit 0 set */
GAME_FN(0x43d1e0, THISCALL, uint32_t, sub_43d1e0, (void *self, uint32_t flags)) {
    CALL_THIS(0x43d200, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
