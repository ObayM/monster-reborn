#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor, then operator delete if the low bit of flags is set */
GAME_FN(0x448f90, THISCALL, uint32_t, SharedRef_DeleteInput, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructInput, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
