#include "../decomp.h"

/* scalar deleting destructor: run destructor, optionally free via operator delete, return this */
GAME_FN(0x43a5e0, THISCALL, uint32_t, Object_DeletingDtor_43a5e0, (void *self, uint32_t flags)) {
    CALL(Object_ResetVtableAndDestroy, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
