#include "../decomp.h"

/* resets an object's vtable and releases its owned sub-object if flagged */
GAME_FN(0x495140, THISCALL, void, OwnedArray_DestructMusic, (void *self)) {
    uint32_t owned = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = ADDR(OwnedArray_MusicVtable);
    if (owned != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL(Mem_Free, owned);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    FIELD(uint32_t, self, 0x4) = 0;
}
