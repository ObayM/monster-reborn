#include "../types/std.h"

/* deleting destructor-style wrapper: runs base destructor and optionally frees the object */
GAME_FN(0x44e130, THISCALL, uint32_t, SharedRef_DeleteTutorial, (SharedRef *self, uint8_t flags)) {
    CALL(SharedRef_DestructTutorial, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
