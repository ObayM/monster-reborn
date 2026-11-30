#include "../decomp.h"

/* checks that the player slot has flag 0x200000 clear and that both 0x5e6 and 0x5f6 checks return zero */
GAME_FN(0x570af0, CDECLCALL, uint32_t, sub_570af0_570af0, (uint32_t param_1)) {
    if ((GAME_VAR(uint32_t, 0xa56430 + (param_1 & 1) * 0xd44) & 0x200000) != 0) {
        return 0;
    }
    if (CALL_CDECL(0x5699c0, 0x5e6) != 0) {
        return 0;
    }
    return CALL_CDECL(0x5699c0, 0x5f6) == 0;
}
