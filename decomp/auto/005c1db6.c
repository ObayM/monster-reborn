#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor and optionally frees the object */
GAME_FN(0x5c1db6, THISCALL, uint32_t, ScalarDeletingDestructor_5c1db6, (void *self, uint32_t flags)) {
    CALL_THIS(0x5c1d5c, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
