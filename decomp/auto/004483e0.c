#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, optionally frees the object, returns this */
GAME_FN(0x4483e0, THISCALL, uint32_t, sub_4483e0, (uint32_t self, uint32_t flags)) {
    CALL(sub_448400, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
