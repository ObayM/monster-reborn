#include "../decomp.h"

/* sets this object's vtable and optionally frees it */
GAME_FN(0x490710, THISCALL, uint32_t *, sub_490710, (uint32_t *self, uint32_t flags)) {
    *self = 0x5dbe48;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
