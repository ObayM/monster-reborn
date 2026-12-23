#include "../decomp.h"

/* destructor-like teardown, then frees `self` when flag bit 0 is set; returns `self` */
GAME_FN(0x484cf0, THISCALL, uint32_t, Obj_DestroyAndFree_484cf0, (uint32_t self, uint32_t flag)) {
    CALL_THIS(0x485d60, self);
    if (flag & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
