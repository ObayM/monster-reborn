#include "../decomp.h"

GAME_FN(0x4573b0, THISCALL, uint32_t, CoinEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(CoinEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
