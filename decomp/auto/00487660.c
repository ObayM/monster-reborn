#include "../decomp.h"

/* scalar deleting destructor: run destructor body, free memory if delete flag set, return this */
GAME_FN(0x487660, THISCALL, uint32_t, ScalarDeletingDtor_487660, (void *self, uint32_t flags)) {
    CALL_THIS(0x487680, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
