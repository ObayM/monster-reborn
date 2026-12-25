#include "../decomp.h"

/* calls the base destructor, then frees this if flag bit 0 is set */
GAME_FN(0x415440, THISCALL, uint32_t, BustUpStart_DeleteBase, (uint32_t self, uint8_t flags)) {
    CALL(BustUpStart_DestructBase, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
