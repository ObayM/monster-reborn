#include "../types/deck_table.h"

/* moves the cursor forward, wrapping from 8 to 0, and hands out the step it lands on; NULL once it is at the newest step */
GAME_FN(0x462fb0, THISCALL, uint32_t, UndoRing_StepForward, (UndoRing *self)) {
    if (self->current == self->newest) {
        return 0;
    }
    self->current = (self->current + 1) % 9;
    return (uint32_t)(uintptr_t)&self->steps[self->current];
}
