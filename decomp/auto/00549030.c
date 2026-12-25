#include "../types/frame_hook.h"

/* vector deleting destructor: destruct, then free if flags bit 0 set */
GAME_FN(0x549030, THISCALL, uint32_t *, Hook_Delete, (Hook *self, uint32_t flags)) {
    CALL(Hook_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t *)self;
}
