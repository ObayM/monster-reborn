#include "../decomp.h"

/* constructor/destructor-style wrapper: initializes self, conditionally frees it, returns self */
GAME_FN(0x548370, THISCALL, uint32_t, sub_548370, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x548510, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
