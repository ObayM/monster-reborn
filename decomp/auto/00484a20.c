#include "../decomp.h"

/* constructor: initializes base then conditionally frees the object with flag bit 0 */
GAME_FN(0x484a20, THISCALL, uint32_t, sub_484a20, (uint32_t self, uint32_t flags)) {
    CALL(Class_Init, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
