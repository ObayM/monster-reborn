#include "../decomp.h"

/* scalar deleting destructor: run cleanup, then free if flag bit 0 set */
GAME_FN(0x4625a0, THISCALL, uint32_t, sub_4625a0, (void *self, uint32_t flags)) {
    CALL_THIS(0x4625c0, self);
    if (flags & 1)
        CALL_CDECL(0x54a2d0, self);
    return (uint32_t)self;
}
