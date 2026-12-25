#include "../decomp.h"

/* walks a contiguous array of 0x10-byte entries looking for one whose filter matches, then invokes ChainMark_Resume on its object */
GAME_FN(0x41fea0, THISCALL, void, ChainMarks_Resume, (uint32_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t cur = self[2];  /* 0x08 */
    uint32_t end = self[3];  /* 0x0c */
    while (cur != end) {
        if (arg3 == 0) {
            uint16_t uVar1 = *(uint16_t *)(*(uint32_t *)(cur + 4) + 0x1a);
            uint32_t v = (uint32_t)uVar1;
            if (arg1 == (v & 1) &&
                arg2 == ((v >> 6) & 0xff) + ((v >> 1) & 0x1f)) {
                CALL(ChainMark_Resume, *(uint32_t *)(cur + 4));
                return;
            }
        }
        if (*(uint32_t *)(*(uint32_t *)(cur + 4) + 0x14) == arg3) {
            CALL(ChainMark_Resume, *(uint32_t *)(cur + 4));
            return;
        }
        cur += 0x10;
    }
}
