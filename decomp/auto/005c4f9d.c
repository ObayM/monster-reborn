#include "../decomp.h"

/* deleting destructor: run destructor body, then free `self` when flag bit 0 is set; returns self */
GAME_FN(0x5c4f9d, THISCALL, uint32_t, TypeInfo_Delete, (void *self, uint32_t flag)) {
    CALL(TypeInfo_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
