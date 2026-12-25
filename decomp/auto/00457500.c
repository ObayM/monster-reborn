#include "../decomp.h"

/* Advances a cursor by 8 and updates a flag against a shifted bound */
GAME_FN(0x457500, THISCALL, void, CoinEffect_Update, (uint8_t *self)) {
    uint32_t eax = (uint32_t)FIELD(int32_t, self, 0x10) + 8u;
    uint32_t edx = (uint32_t)FIELD(int32_t, self, 0x14) + 4u;
    edx <<= 7;
    FIELD(int32_t, self, 0x10) = (int32_t)eax;
    FIELD(uint8_t, self, 0x4) = ((int32_t)eax < (int32_t)edx) ? 1 : 0;
}
