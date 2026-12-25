#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if flag bit 0 is set */
GAME_FN(0x451d00, THISCALL, uint32_t, DuelEndEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelEndEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
