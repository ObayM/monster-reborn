#include "../decomp.h"

/* sets each 3-bit field at [this+0x24] (10 fields) to nonzero/zero according to the matching bit of the mask */
GAME_FN(0x4497d0, THISCALL, void, FieldView_SetBlockedMask, (uint32_t self, int32_t mask)) {
    int32_t i = 0;
    int32_t sh = 0;
    do {
        uint32_t v = FIELD(uint32_t, self, 0x24);
        uint32_t bit = ((uint32_t)(mask >> (i & 31))) & 1;
        uint32_t cur = (((v >> (sh & 31)) & 7) != 0) ? 1 : 0;
        if (cur != bit) {
            uint32_t r;
            if (bit) {
                r = v | (1u << (sh & 31));
            } else {
                r = v & ~(7u << (sh & 31));
            }
            FIELD(uint32_t, self, 0x24) = r;
        }
        sh += 3;
        i++;
    } while (sh < 0x1e);
}
