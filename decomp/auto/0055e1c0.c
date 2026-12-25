#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x55e1c0, THISCALL, void *, Sound_Delete, (void *self, uint32_t flags)) {
    CALL(Sound_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
