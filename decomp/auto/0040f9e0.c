#include "../decomp.h"

/* resets the container and optionally frees it (scalar-deleting destructor) */
GAME_FN(0x40f9e0, THISCALL, uint32_t, Container_DeleteReset_40f9e0, (void *self, uint32_t flags)) {
    CALL_THIS(0x40f9b0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
