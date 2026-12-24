#include "../decomp.h"

/* deletes the object (operator delete) when the flag bit 0 is set */
GAME_FN(0x4969a0, THISCALL, uint32_t, sub_4969a0, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x4969f0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
