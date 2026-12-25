#include "../decomp.h"

/* runs the destructor on this, then frees it if asked; returns this */
GAME_FN(0x410450, THISCALL, void *, Stage_DeleteAlt, (void *self, uint32_t flags)) {
    CALL(Stage_DestructAlt, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
