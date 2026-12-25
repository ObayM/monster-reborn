#include "../decomp.h"

/* constructor-style init; optionally frees/cleans up the object when bit 0 of the flags is set */
GAME_FN(0x474950, THISCALL, uint32_t, sub_474950, (void *self, uint32_t flags)) {
    CALL(Object_Destroy_474a90, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
