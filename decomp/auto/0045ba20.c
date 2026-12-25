#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x45ba20, THISCALL, uint32_t, SharedRef_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(SharedRef_Dtor_45b760, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
