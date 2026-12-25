#include "../decomp.h"

/* thiscall destructor-like cleanup: runs base cleanup and optionally frees the object */
GAME_FN(0x412760, THISCALL, uint32_t, SharedRef_DeleteSceneStack, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructSceneStack, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
