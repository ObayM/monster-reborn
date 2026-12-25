#include "../decomp.h"

/* checks a string against a formatted buffer and flags a match in globals Locale_MatchState/54/38 */
GAME_FN(0x5c984a, STDCALL, uint32_t, Locale_CheckSecondaryCallback, (const char *s)) {
    uint8_t buf[0x78];
    uint32_t esi = CALL(String_HexToInt, s);
    uint32_t t = Locale_CountryIsShort;
    uint32_t m = (t != 0) ? 0xFFFFFFFFu : 0u;
    uint32_t arg2 = (m & 0xFFFFF005u) + 0x1002u;
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), esi, arg2, buf, 0x78);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }
    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, buf) == 0) {
        if (CALL(Locale_IsNotInLangTable, esi) != 0) {
            Locale_MatchState |= 4;
            GAME_VAR(uint32_t, 0xa53a54) = esi;
            GAME_VAR(uint32_t, 0xa53a38) = esi;
        }
    }
    return ((~Locale_MatchState) >> 2) & 1;
}
