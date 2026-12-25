#include "../types/bust_up.h"

/* destructor-like cleanup: runs base cleanup, optionally frees the object, returns this */
GAME_FN(0x417bb0, THISCALL, uint32_t, TrialPanel_Delete, (TrialPanel *self, uint32_t flags)) {
    CALL(TrialPanel_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
