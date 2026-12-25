#include "../decomp.h"

/* destructor that optionally frees the object via its deleting path */
GAME_FN(0x4a9b50, THISCALL, uint32_t, sub_4a9b50, (uint32_t self, uint32_t flags)) {
    CALL(SharedRefNode_Destroy, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
