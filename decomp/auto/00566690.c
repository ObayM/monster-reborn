#include "../decomp.h"

/* scalar deleting destructor: run cleanup, optionally free, and return this */
GAME_FN(0x566690, THISCALL, uint32_t *, sub_566690, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x5666b0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
