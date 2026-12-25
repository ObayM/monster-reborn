#include "../decomp.h"

/* deleting destructor: runs destructor body, optionally frees the object */
GAME_FN(0x411870, THISCALL, uint32_t, sub_411870, (void *self, uint32_t flags)) {
    CALL(sub_411890, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
