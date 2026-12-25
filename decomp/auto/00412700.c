#include "../decomp.h"

/* destructor with optional deleting thunk: always runs dtor, frees when flag bit 0 set */
GAME_FN(0x412700, THISCALL, uint32_t, SharedRef_DtorFlag, (void *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_412260, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
