#include "../decomp.h"

/* calls the base cleanup and, if bit 0 is set, the derived/extra destructor step; returns self */
GAME_FN(0x54b370, THISCALL, uint32_t, SoftCursor_Delete, (uint32_t self, uint32_t param_2)) {
    CALL(SoftCursor_Destruct, self);
    if (param_2 & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
