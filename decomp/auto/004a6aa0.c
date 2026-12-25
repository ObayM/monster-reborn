#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, frees memory if flag bit 0 set */
GAME_FN(0x4a6aa0, THISCALL, uint32_t, Obj_ScalarDeletingDtor_4a6aa0, (uint32_t self, uint32_t flags)) {
    CALL(sub_4a6ac0, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
