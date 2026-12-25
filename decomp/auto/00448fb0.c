#include "../decomp.h"

/* cleans up an object and, if bit 0 of the flag is set, releases its storage */
GAME_FN(0x448fb0, THISCALL, uint32_t, SharedRef_DeletePanel, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructPanel, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
