#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x414bb0, THISCALL, uint32_t, BustUpSummon_Delete, (uint32_t self, uint32_t flags)) {
    CALL(BustUpSummon_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
