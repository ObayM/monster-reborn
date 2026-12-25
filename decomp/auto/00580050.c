#include "../decomp.h"

/* looks up one bit in a table indexed by bits 0..5 of the word at param1+2, unless param3 is nonzero */
GAME_FN(0x580050, CDECLCALL, uint32_t, sub_580050, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    if (param3 != 0) {
        return 0;
    }
    uint32_t word = ((const uint16_t *)(uintptr_t)param1)[1]; /* [param1 + 2] */
    uint32_t bit0 = word & 1;
    uint32_t bits = (word >> 1) & 0x1f;
    uint32_t off = bit0 * 0xd44u + bits * 0x90u;
    uint16_t v = *(const uint16_t *)(uintptr_t)(Place_Flags + off);
    return ((uint32_t)v >> 9) & 1;
}
