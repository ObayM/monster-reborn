#include "../decomp.h"

/* scalar deleting destructor: run destructor, then free the object if the low flag bit is set */
GAME_FN(0x41a7b0, THISCALL, uint32_t, sub_41a7b0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_41a730, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
