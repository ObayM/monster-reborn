#include "../types/duel_list.h"

/* scalar deleting destructor: run the destructor, free the object when the delete flag is set */
GAME_FN(0x43a600, THISCALL, uint32_t, DuelList_Delete, (DuelList *self, uint32_t flags)) {
    CALL(DuelList_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
