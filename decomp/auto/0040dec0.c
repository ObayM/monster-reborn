#include "../types/affect_marks.h"

/* destroys the marks and, when the flag says so, frees the object itself */
GAME_FN(0x40dec0, THISCALL, uint32_t, AffectMarks_Delete, (AffectMarks *self, uint8_t flags)) {
    CALL(AffectMarks_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
