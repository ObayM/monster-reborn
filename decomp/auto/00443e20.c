#include "../decomp.h"

/* resets an object's vtable and optionally frees it */
GAME_FN(0x443e20, THISCALL, uint32_t *, Object_ResetOrFree, (uint32_t *self, uint32_t flags)) {
    *self = STR(0x5daf3c, " >D");
    if (flags & 1) {
        CALL(sub_54a2d0, (uint32_t)self);
    }
    return self;
}
