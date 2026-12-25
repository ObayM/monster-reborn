#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees it, and returns its address */
GAME_FN(0x46e170, THISCALL, uint32_t, TrunkBar_Delete, (void *self, uint32_t flags)) {
    CALL(TrunkBar_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
