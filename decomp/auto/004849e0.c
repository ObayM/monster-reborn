#include "../decomp.h"

/* initializes the object, then optionally calls its cleanup routine */
GAME_FN(0x4849e0, THISCALL, uint32_t, sub_4849e0, (uint32_t self, uint32_t flags)) {
    CALL(sub_4853d0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
