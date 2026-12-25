#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object when the low flag bit is set */
GAME_FN(0x448990, THISCALL, uint32_t, sub_448990, (void *self, uint32_t flags)) {
    CALL(sub_448870, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
