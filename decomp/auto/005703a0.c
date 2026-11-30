#include "../decomp.h"

/* returns a flag bit from either a per-side table or one of two fixed records, depending on the slot index */
GAME_FN(0x5703a0, CDECLCALL, uint32_t, sub_5703a0_5703a0, (uint32_t side, int32_t pos, int32_t off)) {
    int32_t sum;
    uint32_t v;
    uint32_t base;
    if (pos >= 11 && pos <= 15) {
        return 0;
    }
    sum = pos + off;
    if (sum > 10) {
        v = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
        if (side == (v & 1) && (uint32_t)pos == ((v >> 8) & 7)) {
            base = 0xa57864;
        } else {
            base = 0xa578f4;
        }
        return (uint32_t)(GAME_VAR(uint8_t, base + 6) & 1);
    }
    return (uint32_t)(GAME_VAR(uint8_t, 0xa55d7a + (side & 1) * 0x444 + (uint32_t)sum * 0x90) & 1);
}
