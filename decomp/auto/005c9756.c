#include "../decomp.h"

/* callback for EnumSystemLocales: accepts the locale when its language matches the wanted one */
GAME_FN(0x5c9756, STDCALL, uint32_t, Locale_CheckPrimaryCallback, (uint32_t locale_name)) {
    uint8_t buf[0x78];
    uint32_t locale_id = CALL(String_HexToInt, locale_name);
    uint32_t code = (Locale_LanguageIsShort != 0) ? 3u : 0x1001u;
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), locale_id, code, buf, 0x78);
    if (r == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, buf) == 0) {
        if (Locale_LanguageIsShort == 0 && CALL(Locale_CheckCodePage, locale_id, 1) == 0)
            return (~Locale_MatchState >> 2) & 1;
    } else if (Locale_LanguageIsShort != 0 ||
               Locale_PrimaryLength == 0 ||
               CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, buf, Locale_PrimaryLength) != 0 ||
               CALL(Locale_CheckCodePage, locale_id, 0) == 0) {
        return (~Locale_MatchState >> 2) & 1;
    }

    Locale_MatchState |= 4;
    GAME_VAR(uint32_t, 0xa53a54) = locale_id;
    GAME_VAR(uint32_t, 0xa53a38) = locale_id;
    return (~Locale_MatchState >> 2) & 1;
}
