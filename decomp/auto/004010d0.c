#include "../decomp.h"

/* destructor helper: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x4010d0, THISCALL, uint32_t, Object_Destroy_4010d0, (uint32_t *self, uint32_t flags)) {
    CALL(Object_Destruct_4010f0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
