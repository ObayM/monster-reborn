#include "../types/std.h"

GAME_FN(0x486220, THISCALL, uint32_t, SharedRef_DeleteFileWindow, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructFileWindow, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
