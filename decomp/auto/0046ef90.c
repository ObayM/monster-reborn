#include "../types/deck_card_info.h"

/* Scalar deleting destructor: lets go of the object, frees it when asked to. */
GAME_FN(0x46ef90, THISCALL, DeckCardInfo *, DeckCardInfo_Delete, (DeckCardInfo *self, uint32_t flags)) {
    CALL(DeckCardInfo_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
