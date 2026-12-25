#include "../decomp.h"

/* scalar deleting destructor: runs destructor, frees if flag bit 0 is set, returns this */
GAME_FN(0x456a30, THISCALL, uint32_t, DiceEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DiceEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
