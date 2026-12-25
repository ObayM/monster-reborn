#include "../decomp.h"

/* returns bit 3 of a table entry indexed by a byte of param_2, with a validity check */
GAME_FN(0x57c2b0, CDECLCALL, uint32_t, sub_57c2b0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t low = param_2 & 1;
    uint32_t index;

    if (high >= 5) {
        return 0;
    }

    index = high * 0x90 + low * 0xd44;

    if ((GAME_VAR(uint16_t, Place_Card + index) & 0xfff) == 0) {
        return 0;
    }

    return (GAME_VAR(uint32_t, Place_State + index) >> 3) & 1;
}
