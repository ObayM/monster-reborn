#include "../types/phase_buttons.h"

/* frees the object's parts, and the object itself when asked to */
GAME_FN(0x4811d0, THISCALL, uint32_t, PhaseButtons_Delete, (PhaseButtons *self, uint32_t flags)) {
    CALL(DuelPhase_DestructParts, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
