#include "../decomp.h"

/* resets the container and optionally frees it (scalar-deleting destructor) */
GAME_FN(0x40f9e0, THISCALL, uint32_t, Buffer_Delete, (void *self, uint32_t flags)) {
    CALL(Buffer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
