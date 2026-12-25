#include "../decomp.h"

/* scalar deleting destructor: runs destructor body, then frees the object if the low bit of the flag is set */
GAME_FN(0x440bb0, THISCALL, uint32_t, CoinDialog_Delete, (void *self, uint32_t flags)) {
    CALL(CoinDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
