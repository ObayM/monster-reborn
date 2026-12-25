#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, optionally frees, returns this */
GAME_FN(0x45ba60, THISCALL, uint32_t, ScalarDelete_45ba60, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Destructor, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
