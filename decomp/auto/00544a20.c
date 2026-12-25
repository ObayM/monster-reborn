#include "../decomp.h"

/* destroys a string-pair object, then optionally frees its storage */
GAME_FN(0x544a20, THISCALL, uint32_t, Font_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(Font_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
