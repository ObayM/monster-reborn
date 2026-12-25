#include "../decomp.h"

/* destructor-like cleanup; if the low flag bit is set, also frees self */
GAME_FN(0x40dec0, THISCALL, uint32_t, AffectMarks_Delete, (uint32_t self, uint8_t flags)) {
    CALL(AffectMarks_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
