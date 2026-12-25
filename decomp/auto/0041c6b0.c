#include "../decomp.h"

/* scalar deleting destructor: destroys the object and optionally frees its memory */
GAME_FN(0x41c6b0, THISCALL, uint32_t, ScalarDelete_41c6b0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Dtor_41c450, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
