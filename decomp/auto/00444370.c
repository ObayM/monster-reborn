#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup, then frees the object when flag bit 0 is set */
GAME_FN(0x444370, THISCALL, uint32_t, ScalarDeletingDestructor_444370, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Clear, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
