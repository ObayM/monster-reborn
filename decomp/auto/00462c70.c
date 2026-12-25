#include "../types/deck_table.h"

/* constructs the nine undo steps and clears the ring's three indices */
GAME_FN(0x462c70, THISCALL, void *, UndoRing_Construct, (UndoRing *self)) {
    CALL(Array_ConstructEach, self, sizeof(UndoStep), 9, AT_Vector_Construct, AT_Vector_FreeEntries);
    self->newest = 0;
    self->oldest = 0;
    self->current = 0;
    return self;
}
