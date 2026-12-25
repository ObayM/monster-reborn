#include "../decomp.h"

/* CRT locale init: derives locale info from a string and enumerates system locales */
GAME_FN(0x5c9700, CDECLCALL, void, sub_5c9700, (void)) {
    uint32_t len = CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a48));
    GAME_VAR(uint32_t, 0xa53a44) = (len == 3) ? 1 : 0;
    if (len == 3) {
        GAME_VAR(uint32_t, 0xa53a40) = 2;
    } else {
        uint32_t r = CALL(StrCountLeadingAlpha_5c9b26, GAME_VAR(uint32_t, 0xa53a48));
        GAME_VAR(uint32_t, 0xa53a40) = r;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da104), 0x5c9756, 1);
    if ((GAME_VAR(uint8_t, 0xa53a50) & 4) == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
    }
}
