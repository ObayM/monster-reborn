#include "../decomp.h"

/* checks object flags and global state, toggles two settings, returns 0 or 0x7f */
GAME_FN(0x589920, CDECLCALL, uint16_t, sub_589920, (uint8_t *param)) {
    if ((FIELD(uint8_t, param, 4) & 4) != 0) {
        return 0;
    }
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80) {
        return 0;
    }
    uint32_t bit = FIELD(uint8_t, param, 2) & 1;
    CALL_CDECL(0x578b60, bit, 1u);
    uint32_t bit2 = FIELD(uint8_t, param, 2) & 1;
    CALL_CDECL(0x5787f0, 1u - bit2, 1000u);
    return 0x7fu;
}
