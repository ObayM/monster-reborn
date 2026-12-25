#include "../decomp.h"

/* CRT locale init: derives locale info from a string and enumerates system locales */
GAME_FN(0x5c9700, CDECLCALL, void, Locale_InitPrimary, (void)) {
    uint32_t len = CALL(Crt_StrLen, Locale_WantedLanguage);
    Locale_LanguageIsShort = (len == 3) ? 1 : 0;
    if (len == 3) {
        Locale_PrimaryLength = 2;
    } else {
        uint32_t r = CALL(String_CountLeadingAlpha, Locale_WantedLanguage);
        Locale_PrimaryLength = r;
    }
    WIN32(EnumSystemLocalesA, AT_Locale_CheckPrimaryCallback, 1);
    if ((GAME_VAR(uint8_t, ADDR(Locale_MatchState)) & 4) == 0) {
        Locale_MatchState = 0;
    }
}
