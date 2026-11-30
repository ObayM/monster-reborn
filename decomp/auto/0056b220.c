#include "../decomp.h"

/* returns whether the low nibble of the global byte at 0xa577f4 equals the 16-bit result of sub_569660(arg) */
GAME_FN(0x56b220, CDECLCALL, uint32_t, sub_56b220_56b220, (uint32_t param_1)) {
    uint32_t r = CALL_CDECL(0x569660, param_1);
    uint16_t ax = (uint16_t)r;
    uint32_t cx = GAME_VAR(uint8_t, 0xa577f4) & 0xf;
    return ((uint16_t)cx == ax) ? 1 : 0;
}
