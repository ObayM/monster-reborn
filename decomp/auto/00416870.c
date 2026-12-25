#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x416870, THISCALL, void *, BustUpReaction_Delete, (void *self, uint32_t flags)) {
    CALL(BustUpReaction_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
