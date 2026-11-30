#include "../decomp.h"

/* checks whether a player slot (param & 1) has a nonzero result after calling the 0x5a0d60 helper */
GAME_FN(0x5a0dd0, CDECLCALL, uint32_t, sub_5a0dd0, (uint32_t param_1)) {
    uint32_t off;
    if (GAME_VAR(uint16_t, 0xa577f8) == 0) {
        return 0;
    }
    off = (param_1 & 1) * 0xd44;
    if ((GAME_VAR(uint32_t, 0xa56430 + off) & 0x40000) != 0) {
        return 0;
    }
    CALL_CDECL(0x5a0d60, 0xa55d64, param_1, 0, 1);
    return GAME_VAR(uint16_t, 0xa55d6e + off) != 0;
}
