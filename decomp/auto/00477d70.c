#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if bit 0 of flags is set */
GAME_FN(0x477d70, THISCALL, uint32_t, Obj_ScalarDelete_477d70, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_477a00, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
