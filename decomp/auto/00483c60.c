#include "../decomp.h"

GAME_FN(0x483c60, THISCALL, uint32_t, DuelEndBanner_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelEndBanner_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
