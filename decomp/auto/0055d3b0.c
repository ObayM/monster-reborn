#include "../decomp.h"

/* base destructor wrapper; frees the object itself when the flags say so */
GAME_FN(0x55d3b0, THISCALL, uint32_t, SceneRef_Delete, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_PopScene, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
