#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x482d40, THISCALL, uint32_t, Obj_ScalarDeletingDtor_482d40, (uint32_t self, uint32_t flags)) {
    CALL(SharedStr_Dtor, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
