#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x40c310, THISCALL, void *, SharedRef_DeleteCardView, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructCardView, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
