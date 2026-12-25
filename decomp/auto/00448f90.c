#include "../decomp.h"

/* scalar deleting destructor: runs base destructor, then operator delete if the low bit of flags is set */
GAME_FN(0x448f90, THISCALL, uint32_t, ScalarDeletingDtor_448f90, (void *self, uint32_t flags)) {
    CALL(SharedRef_Destroy_448d30, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
