#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, optionally frees the object */
GAME_FN(0x44f8b0, THISCALL, uint32_t, sub_44f8b0, (uint32_t self, uint32_t flags)) {
    CALL(sub_44f8d0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
