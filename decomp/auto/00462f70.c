#include "../types/deck_table.h"

/* hands out the undo step at the cursor and moves the cursor back, wrapping from 0 to 8; NULL once it has reached the oldest step */
GAME_FN(0x462f70, THISCALL, uint32_t, UndoRing_StepBack, (UndoRing *self)) {
    uint32_t index = self->current;
    if (index == self->oldest) {
        return 0;
    }
    uint32_t slot = (uint32_t)(uintptr_t)&self->steps[index];
    self->current = (index == 0) ? 8 : index - 1;
    return slot;
}
