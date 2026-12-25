#include "../decomp.h"

/* deleting-destructor style wrapper: runs cleanup and optionally frees the object */
GAME_FN(0x46eb60, THISCALL, uint32_t, sub_46eb60, (uint32_t self, uint32_t flags)) {
    CALL(Obj_Dtor_46eb80, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
