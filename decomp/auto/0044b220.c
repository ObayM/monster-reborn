#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set */
GAME_FN(0x44b220, THISCALL, uint32_t, Obj_ScalarDeletingDtor_44b220, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_44b240, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
