#include "../decomp.h"

/* destructor helper: run cleanup, then conditionally free the object; returns the object pointer */
GAME_FN(0x463be0, THISCALL, uint32_t, Label_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Label_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
