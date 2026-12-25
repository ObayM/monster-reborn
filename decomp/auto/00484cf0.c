#include "../decomp.h"

/* destructor-like teardown, then frees `self` when flag bit 0 is set; returns `self` */
GAME_FN(0x484cf0, THISCALL, uint32_t, Obj_DestroyAndFree, (uint32_t self, uint32_t flag)) {
    CALL(Obj_Shutdown, self);
    if (flag & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
