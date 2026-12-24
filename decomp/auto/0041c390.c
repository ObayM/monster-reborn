#include "../decomp.h"

/* scalar deleting destructor: run destructor, optionally free memory, return this */
GAME_FN(0x41c390, THISCALL, uint32_t, Destructor_41c390, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x41c3b0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
