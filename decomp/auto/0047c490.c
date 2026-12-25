#include "../decomp.h"

GAME_FN(0x47c490, THISCALL, uint32_t, LifeDisplay_Delete, (uint32_t self, uint32_t flags)) {
    CALL(LifeDisplay_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
