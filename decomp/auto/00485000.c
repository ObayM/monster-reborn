#include "../decomp.h"

/* scalar deleting destructor: run destructor body, then free this when bit 0 is set */
GAME_FN(0x485000, THISCALL, uint32_t, ScalarDeletingDtor_485000, (void *self, uint32_t flags)) {
    CALL(SharedRefHolder_Release, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
