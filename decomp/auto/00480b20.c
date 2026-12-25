#include "../types/phase_buttons.h"

/* destructor, deleting the object itself when asked to */
GAME_FN(0x480b20, THISCALL, uint32_t, PhaseName_Delete, (PhaseName *self, uint32_t flags)) {
    CALL(DuelPhaseName_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
