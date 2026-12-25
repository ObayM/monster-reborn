#include "../decomp.h"

/* constructor body; frees the object via Mem_Free when the flags byte has bit 0 set */
GAME_FN(0x43f3b0, THISCALL, uint32_t, Dialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Dialog_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
