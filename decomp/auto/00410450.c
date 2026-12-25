#include "../decomp.h"

/* runs a constructor/method on this, then conditionally frees it; returns this */
GAME_FN(0x410450, THISCALL, void *, ConstructOrFree_410450, (void *self, uint32_t flags)) {
    CALL(sub_410470, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
