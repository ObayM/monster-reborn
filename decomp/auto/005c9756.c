#include "../decomp.h"

/* checks a handle/entry and updates the global state flags; returns 1 if bit 2 of the state is clear */
GAME_FN(0x5c9756, STDCALL, uint32_t, Locale_CheckPrimaryCallback, (uint32_t param_1)) {
    uint8_t buf[0x78];
    uint32_t h = CALL(String_HexToInt, param_1);
    uint32_t flags = (Locale_LanguageIsShort != 0) ? 3u : 0x1001u;
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), h, flags, buf, 0x78);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }
    r = CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, buf);
    if (r == 0) {
        if (Locale_LanguageIsShort == 0) {
            if (CALL(Locale_CheckCodePage, h, 1) == 0) goto done;
        }
    } else {
        if (Locale_LanguageIsShort != 0) goto done;
        if (Locale_PrimaryLength == 0) goto done;
        if (CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, buf, Locale_PrimaryLength) != 0) goto done;
        if (CALL(Locale_CheckCodePage, h, 0) == 0) goto done;
    }
    Locale_MatchState |= 4;
    GAME_VAR(uint32_t, 0xa53a54) = h;
    GAME_VAR(uint32_t, 0xa53a38) = h;
done:
    return (~Locale_MatchState >> 2) & 1;
}
