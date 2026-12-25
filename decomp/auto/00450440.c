#include "../decomp.h"

GAME_FN(0x450440, THISCALL, uint32_t, ActivateEffect_Delete, (uint32_t self, uint8_t flags)) {
    CALL(ActivateEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
