#include "../decomp.h"

/* resets the container and optionally frees it (scalar-deleting destructor) */
GAME_FN(0x40f9e0, THISCALL, uint32_t, Container_DeleteReset, (void *self, uint32_t flags)) {
    CALL(Container_Reset, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return (uint32_t)self;
}
