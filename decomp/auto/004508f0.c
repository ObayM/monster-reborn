#include "../decomp.h"

/* the deleting destructor of a show-card effect */
GAME_FN(0x4508f0, THISCALL, uint32_t, ShowCardEffect_Delete, (uint32_t self, uint8_t flags)) {
    CALL(ShowCardEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
