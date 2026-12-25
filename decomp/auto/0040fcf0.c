#include "../decomp.h"

/* scalar deleting destructor: run cleanup, optionally free the object, return this */
GAME_FN(0x40fcf0, THISCALL, uint32_t, Object_ScalarDelete, (void *self, uint32_t flags)) {
    CALL(Obj_Dtor_40fc20, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
