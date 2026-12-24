#include "../decomp.h"

/* calls the object's reset/init helper, then optionally frees it when flag bit 0 is set */
GAME_FN(0x48d9b0, THISCALL, uint32_t, sub_48d9b0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x48d9d0, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
