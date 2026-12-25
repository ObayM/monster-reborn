#include "../decomp.h"

/* cleans up an object and, if bit 0 of the flag is set, releases its storage */
GAME_FN(0x448fb0, THISCALL, uint32_t, Obj_Cleanup_448fb0, (uint32_t self, uint32_t flags)) {
    CALL(RefNode_Destroy_448fd0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
