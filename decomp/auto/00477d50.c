#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if the low bit of flags is set */
GAME_FN(0x477d50, THISCALL, uint32_t, sub_477d50, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_4778e0, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
