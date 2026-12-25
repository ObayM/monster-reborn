#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object if bit 0 of flags is set */
GAME_FN(0x415b50, THISCALL, uint32_t, BustUpResult_Delete, (uint32_t self, uint32_t flags)) {
    CALL(BustUpResult_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
