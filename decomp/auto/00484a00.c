#include "../decomp.h"

/* scalar deleting destructor: runs base cleanup and conditionally frees the object */
GAME_FN(0x484a00, THISCALL, uint32_t, Destructor_484a00, (void *self, uint32_t flags)) {
    CALL(sub_485580, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
