#include "../decomp.h"

/* initializes locale-related globals; enumerates system locales and validates a flag set */
GAME_FN(0x5c9475, CDECLCALL, void, InitLocaleGlobals_5c9475, (void)) {
    uint32_t len1, len2;

    len1 = CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a48));
    GAME_VAR(uint32_t, 0xa53a44) = (len1 == 3) ? 1 : 0;

    len2 = CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a4c));
    GAME_VAR(uint32_t, 0xa53a38) = 0;
    GAME_VAR(uint32_t, 0xa53a3c) = (len2 == 3) ? 1 : 0;

    if (GAME_VAR(uint32_t, 0xa53a44) != 0) {
        GAME_VAR(uint32_t, 0xa53a40) = 2;
    } else {
        GAME_VAR(uint32_t, 0xa53a40) = CALL(StrCountLeadingAlpha_5c9b26, GAME_VAR(uint32_t, 0xa53a48));
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da104), AT_CheckDevice_5c94fc, 1);

    {
        uint32_t v = GAME_VAR(uint32_t, 0xa53a50);
        if ((v & 0x100) == 0 || (v & 0x200) == 0 || (v & 7) == 0) {
            GAME_VAR(uint32_t, 0xa53a50) = 0;
        }
    }
}
