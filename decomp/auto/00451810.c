#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x451810, THISCALL, void *, Obj_DeletingDtor_451810, (void *self, uint32_t flags)) {
    CALL(sub_451830, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
