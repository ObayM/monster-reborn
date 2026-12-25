#include "../decomp.h"

/* enumeration callback: looks the locale up, compares its name, and flags a match in Locale_MatchState and the two id globals */
GAME_FN(0x5c984a, STDCALL, uint32_t, Locale_CheckSecondaryCallback, (const char *s)) {
    uint32_t id = (uint32_t)CALL(String_HexToInt, s);
    uint32_t type = Locale_CountryIsShort ? 7 : 0x1002;
    uint8_t buf[0x78];

    if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, type, buf, 0x78) == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, buf) == 0 && CALL(Locale_IsNotInLangTable, id) != 0) {
        Locale_MatchState |= 4;
        GAME_VAR(uint32_t, 0xa53a54) = id;
        GAME_VAR(uint32_t, 0xa53a38) = id;
    }

    return (Locale_MatchState & 4) == 0;
}
