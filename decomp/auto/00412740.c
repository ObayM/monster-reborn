#include "../decomp.h"

/* calls base initializer, then optionally frees the object */
GAME_FN(0x412740, THISCALL, uint32_t, sub_412740, (void *self, uint32_t flags)) {
    CALL_THIS(0x412340, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
