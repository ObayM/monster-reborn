#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x4969c0, THISCALL, void *, Canvas_DeleteDerived, (void *self, uint32_t flags)) {
    CALL_THIS(0x4969e0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
