#include "../decomp.h"

/* scalar deleting destructor: destructs the card view and optionally frees its memory */
GAME_FN(0x4188d0, THISCALL, void *, CardView_Delete, (void *self, uint32_t flags)) {
    CALL(CardView_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
