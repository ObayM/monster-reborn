#include "../decomp.h"

/* scalar deleting destructor: run destructor, free if bit 0 set, return this */
GAME_FN(0x46ef90, THISCALL, uint32_t, DeckCardInfo_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DeckCardInfo_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
