#include "../decomp.h"

/* calls base cleanup, optionally releases/deletes the object, and returns the object pointer */
GAME_FN(0x4811d0, THISCALL, uint32_t, PhaseButtons_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelPhase_DestructParts, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
