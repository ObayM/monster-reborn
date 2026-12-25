#include "../decomp.h"

GAME_FN(0x549110, THISCALL, uint32_t, UnderHook_Delete, (uint32_t self, uint32_t flag)) {
    CALL(UnderHook_Destruct, self);
    if ((flag & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
