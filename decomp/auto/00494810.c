#include "../types/win_app.h"

/* if the slot owns its entry, free it */
GAME_FN(0x494810, THISCALL, void, ThreadTable_FreeSlot, (ThreadSlot *self)) {
    if (self->owns != 0) {
        CALL(Mem_Free, (uint32_t)self->entry);
    }
}
