#include "../decomp.h"

/* destroys the object and conditionally frees its storage when flag bit 0 is set */
GAME_FN(0x44cd40, THISCALL, uint32_t, PlaceMarks_Delete, (uint32_t self, uint32_t flags)) {
    CALL(PlaceMarks_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
