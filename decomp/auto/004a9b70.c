#include "../decomp.h"

/* deleting destructor: destroys, then frees the object when the caller asked for it */
GAME_FN(0x4a9b70, THISCALL, uint32_t, ScoreArray_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ScoreArray_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}
