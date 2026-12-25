#include "../decomp.h"

/* Deleting destructor: destroys the bar, then frees it when the flag asks for it */
GAME_FN(0x46eb60, THISCALL, uint32_t, DetailBar_Delete, (void *self, uint32_t flags)) {
    CALL(DetailBar_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
