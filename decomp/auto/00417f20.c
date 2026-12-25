#include "../decomp.h"

/* destructor: runs base cleanup, then frees the object if the delete flag is set */
GAME_FN(0x417f20, THISCALL, uint32_t, Destructor_417f20, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_417e40, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
