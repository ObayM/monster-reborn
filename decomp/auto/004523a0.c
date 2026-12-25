#include "../decomp.h"

/* constructor-like init followed by optional cleanup/deletion of the object */
GAME_FN(0x4523a0, THISCALL, void *, sub_4523a0, (void *self, uint32_t flags)) {
    CALL(sub_4523c0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
