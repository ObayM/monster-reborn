#include "../decomp.h"

/* scalar deleting destructor: runs the destructor and frees the object if bit 0 of flags is set */
GAME_FN(0x415190, THISCALL, void *, BustUpStart_Delete, (void *self, uint32_t flags)) {
    CALL(BustUpStart_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
