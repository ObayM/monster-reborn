#include "../decomp.h"

/* constructor zeroing fields and setting vtable ScoreArray_Vtable */
GAME_FN(0x4a9a70, THISCALL, void *, ScoreArray_Construct, (void *self)) {
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(ScoreArray_Vtable);
    return self;
}
