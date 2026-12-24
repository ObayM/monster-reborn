#include "../decomp.h"

/* terminates the process after optional cleanup on fatal error */
GAME_FN(0x5c5f85, CDECLCALL, uint32_t, sub_5c5f85, (uint32_t param)) {
    if (GAME_VAR(uint32_t, 0xa53928) == 1) {
        CALL_CDECL(0x5ccc20);
    }
    CALL_CDECL(0x5ccc59, param);
    return CALL_STD(GAME_VAR(uint32_t, 0x5da138), 0xffu);
}
