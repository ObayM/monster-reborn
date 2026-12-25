#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if flag bit 0 is set, returns this */
GAME_FN(0x497870, THISCALL, void *, Canvas_Delete, (void *self, uint32_t flags)) {
    CALL(Canvas_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
