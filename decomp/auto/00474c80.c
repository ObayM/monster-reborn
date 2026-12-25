#include "../decomp.h"

/* deleting destructor: runs the destructor, optionally frees the object, returns this */
GAME_FN(0x474c80, THISCALL, uint32_t, Object_Destroy_474c80, (void *self, uint32_t flags)) {
    CALL(sub_474970, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
