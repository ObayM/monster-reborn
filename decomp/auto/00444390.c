#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x444390, THISCALL, uint32_t, ScalarDeletingDestructor_444390, (void *self, uint32_t flags)) {
    CALL(SharedRefNode_Reset, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
