#include "../decomp.h"

/* destroys the object, then optionally frees its storage */
GAME_FN(0x47c2a0, THISCALL, uint32_t, SharedRef_ScalarDelete, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Destroy_47c240, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
