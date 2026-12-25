#include "../decomp.h"

/* constructor/finalizer wrapper: runs init then, if flag bit 0 set, destroys via Mem_Free */
GAME_FN(0x45e3b0, THISCALL, uint32_t, HelpTip_Delete, (void *self, uint32_t flag)) {
    CALL(HelpWindow_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
