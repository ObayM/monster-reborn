#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the flag bit is set */
GAME_FN(0x54b0d0, THISCALL, uint32_t, ScalarDeletingDestructor_54b0d0, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x54b0f0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
