#include "../types/bust_up.h"

/* scalar deleting destructor */
GAME_FN(0x416870, THISCALL, void *, BustUpReaction_Delete, (BustUpReaction *self, uint32_t flags)) {
    CALL(BustUpReaction_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
