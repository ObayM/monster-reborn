#include "../decomp.h"

/* runs a constructor/method on this, then conditionally frees it; returns this */
GAME_FN(0x410450, THISCALL, void *, Stage_DeleteAlt, (void *self, uint32_t flags)) {
    CALL(Stage_DestructAlt, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
