#include "../decomp.h"

/* sets the object's vtable, optionally frees this object, and returns it */
GAME_FN(0x496960, THISCALL, uint32_t *, sub_496960, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = STR(0x5dc534, "`iI");
    if (flags & 1) {
        CALL(sub_54a2d0, (uint32_t)self);
    }
    return self;
}
