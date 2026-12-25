#include "../types/std.h"

/* lets go of the object this ref points at; flags & 1 also frees the ref itself */
GAME_FN(0x40eb10, THISCALL, uint32_t, SharedRef_DeleteImage, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructImage, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
