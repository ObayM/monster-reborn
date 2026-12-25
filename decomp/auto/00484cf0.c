#include "../decomp.h"

/* destructor-like teardown, then frees `self` when flag bit 0 is set; returns `self` */
GAME_FN(0x484cf0, THISCALL, uint32_t, LanScreen_Delete, (uint32_t self, uint32_t flag)) {
    CALL(LanScreen_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
