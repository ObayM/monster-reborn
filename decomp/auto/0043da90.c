#include "../decomp.h"

GAME_FN(0x43da90, THISCALL, uint32_t, BanishEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(BanishEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
