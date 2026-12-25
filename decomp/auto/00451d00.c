#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x451d00, THISCALL, uint32_t, Obj_ScalarDeletingDtor_451d00, (uint32_t self, uint32_t flags)) {
    CALL(sub_451d20, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
