#include "../decomp.h"

/* determines whether a locale string has length 3, enumerates system locales, and clears a flag */
GAME_FN(0x5c9813, CDECLCALL, uint32_t, InitLocaleInfo_5c9813, (void)) {
    uint32_t len = CALL_CDECL(0x5c6070, GAME_VAR(uint32_t, 0xa53a4c));
    uint32_t result;

    GAME_VAR(uint32_t, 0xa53a3c) = (len == 3);

    result = CALL_STD(GAME_VAR(uint32_t, 0x5da104), (uint32_t)0x5c984a, 1u);

    if ((GAME_VAR(uint8_t, 0xa53a50) & 4u) == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
    }

    return result;
}
