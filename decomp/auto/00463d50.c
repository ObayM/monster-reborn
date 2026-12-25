#include "../decomp.h"

/* destroys a 9-element array of 24-byte objects using VectorDtorIterator */
GAME_FN(0x463d50, THISCALL, uint32_t, UndoRing_Destruct, (uint32_t ptr)) {
    return CALL(Array_DestructEach, ptr, 0x18, 9, AT_Vector_FreeEntries);
}
