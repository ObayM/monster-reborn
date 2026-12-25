#include "../decomp.h"

/* destructor-like cleanup; frees the object when the delete flag is set and returns this */
GAME_FN(0x4769c0, THISCALL, uint32_t, sub_4769c0, (void *self, uint32_t flags)) {
    CALL(sub_4769e0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
