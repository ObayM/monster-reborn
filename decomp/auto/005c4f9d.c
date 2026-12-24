#include "../decomp.h"

/* deleting destructor: run destructor body, then free `self` when flag bit 0 is set; returns self */
GAME_FN(0x5c4f9d, THISCALL, uint32_t, ScalarDeletingDtor_5c4f9d, (void *self, uint32_t flag)) {
    CALL_THIS(0x5c4f74, self);
    if (flag & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
