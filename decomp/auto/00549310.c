#include "../decomp.h"

/* calls base init, then frees the object if the low flag bit is set */
GAME_FN(0x549310, THISCALL, uint32_t, GdiHook_Delete, (uint32_t self, uint32_t flag)) {
    CALL(GdiHook_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
