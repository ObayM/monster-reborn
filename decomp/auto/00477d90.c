#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x477d90, THISCALL, uint32_t, Obj_DeletingDtor_477d90, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_477a80, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
