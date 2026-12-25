#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag is set */
GAME_FN(0x477dd0, THISCALL, uint32_t, sub_477dd0, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Cleanup, self);
    if (((uint8_t)flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
