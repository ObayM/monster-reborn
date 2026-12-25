#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x415b50, THISCALL, uint32_t, Obj_ScalarDeletingDtor_415b50, (uint32_t self, uint32_t flags)) {
    CALL(Obj_Destroy_415b70, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
