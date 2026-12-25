#include "../decomp.h"

/* scalar-deleting destructor: runs the destructor, then frees the object if the delete flag is set */
GAME_FN(0x41c350, THISCALL, uint32_t, SharedRefHolder_ScalarDtor, (uint32_t self, uint32_t flags)) {
    CALL(SharedRefHolder_Dtor, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
