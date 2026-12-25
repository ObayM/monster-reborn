#include "../types/frame_hook.h"

GAME_FN(0x549110, THISCALL, uint32_t, UnderHook_Delete, (Hook *self, uint32_t flag)) {
    CALL(UnderHook_Destruct, self);
    if (flag & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
