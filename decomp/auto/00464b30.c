#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x464b30, THISCALL, void *, Obj_ScalarDeletingDtor_464b30, (void *self, uint32_t flags)) {
    CALL(sub_464b50, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
