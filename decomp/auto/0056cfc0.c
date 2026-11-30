#include "../decomp.h"

/* clears the low 12 bits of entry [idx] in one of two per-side tables, if idx is below that side's count */
GAME_FN(0x56cfc0, CDECLCALL, void, sub_56cfc0_56cfc0, (uint32_t side, int32_t idx)) {
    uint32_t s = side & 1;
    uint32_t cnt = GAME_VAR(uint8_t, 0xa55d68 + s * 0xd44);
    if (idx < (int32_t)cnt) {
        uint32_t *p = (uint32_t *)(0xa56434 + (uint32_t)(idx + s * 0x351) * 4);
        *p &= 0xfffff000;
    }
}
