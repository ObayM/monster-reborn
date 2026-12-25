#include "../decomp.h"

/* destructor-like cleanup: runs base cleanup, optionally frees the object, returns this */
GAME_FN(0x417bb0, THISCALL, uint32_t, TrialPanel_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TrialPanel_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
