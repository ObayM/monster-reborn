#include "../decomp.h"

/* constructor that optionally frees the object when bit 0 of the flag is set */
GAME_FN(0x4a7b80, THISCALL, uint32_t, sub_4a7b80, (uint32_t self, uint32_t flags)) {
    CALL(RefNode_Destroy_4a7b20, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
