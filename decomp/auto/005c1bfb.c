#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor and optionally frees the object */
GAME_FN(0x5c1bfb, THISCALL, uint32_t, ScalarDeletingDestructor_5c1bfb, (void *self, uint32_t flags)) {
    CALL(ExceptionDerived_Dtor_5c1bbe, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
