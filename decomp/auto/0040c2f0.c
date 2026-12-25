#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x40c2f0, THISCALL, void *, SharedRef_DeleteEffect, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructEffect, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
