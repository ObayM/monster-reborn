#include "../decomp.h"

/* deleting-destructor style wrapper: runs cleanup and optionally frees the object */
GAME_FN(0x46eb60, THISCALL, uint32_t, DetailBar_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DetailBar_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
