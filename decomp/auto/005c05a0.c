#include "../decomp.h"

/* one-time init: clears state block, stores param, runs setup; returns 1 on success, 0 otherwise */
GAME_FN(0x5c05a0, CDECLCALL, uint8_t, sub_5c05a0, (uint32_t param)) {
    if (GAME_VAR(uint8_t, 0xa53898) != 0) {
        return 0;
    }
    CALL_CDECL(0x5c0540, 0xa53880, 0, 6);
    if (param == 0) {
        CALL_CDECL(0x5c0600);
        return 0;
    }
    GAME_VAR(uint32_t, 0xa5389c) = param;
    if ((uint8_t)CALL_CDECL(0x5c0b60) == 0) {
        CALL_CDECL(0x5c0600);
        return 0;
    }
    GAME_VAR(uint32_t, 0x5f0a20) = 0x7f;
    GAME_VAR(uint8_t, 0xa53898) = 1;
    return 1;
}
