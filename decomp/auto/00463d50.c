#include "../types/deck_table.h"

/* destroys the ring's nine undo steps */
GAME_FN(0x463d50, THISCALL, uint32_t, UndoRing_Destruct, (UndoRing *ring)) {
    return CALL(Array_DestructEach, ring, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
}
