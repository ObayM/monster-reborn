#include "../types/deck_store.h"

GAME_FN(0x410130, THISCALL, uint32_t, SaveFile_Delete, (SaveFile *self, uint32_t flags)) {
    CALL(SaveFile_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
