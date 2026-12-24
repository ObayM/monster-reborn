#include "../decomp.h"

/* resets an object's vtable and optionally frees it */
GAME_FN(0x443e20, THISCALL, uint32_t *, Object_ResetOrFree_443e20, (uint32_t *self, uint32_t flags)) {
    *self = 0x5daf3c;
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, (uint32_t)self);
    }
    return self;
}
