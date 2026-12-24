#include "../decomp.h"

/* likely scalar deleting destructor: runs base destructor and optionally frees */
GAME_FN(0x5440b0, THISCALL, uint32_t, ScalarDeletingDtor_5440b0, (void *self, uint32_t flags)) {
    CALL_THIS(0x543f70, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
