#include "../decomp.h"

/* calls a base cleanup routine, then optionally releases the object when flag bit 0 is set */
GAME_FN(0x480b20, THISCALL, uint32_t, PhaseName_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelPhaseName_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
