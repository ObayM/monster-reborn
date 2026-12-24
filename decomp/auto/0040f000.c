#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees `self` when the low flag bit is set */
GAME_FN(0x40f000, THISCALL, uint32_t, ScalarDeletingDtor_40f000, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x40eb30, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
