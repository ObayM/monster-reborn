#include "../decomp.h"

/* MSVC scalar deleting destructor: runs the destructor and optionally frees the object */
GAME_FN(0x484cd0, THISCALL, uint32_t, sub_484cd0, (void *self, uint8_t flags)) {
    CALL(sub_485a70, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
