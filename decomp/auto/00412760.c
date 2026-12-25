#include "../decomp.h"

/* scalar deleting destructor: always runs the destructor, frees the object when flag bit 0 is set */
GAME_FN(0x412760, THISCALL, uint32_t, SharedRef_DeleteSceneStack, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructSceneStack, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
