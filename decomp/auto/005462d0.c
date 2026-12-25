#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x5462d0, THISCALL, void *, Picture_Delete, (void *self, uint32_t flags)) {
    CALL(Picture_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
