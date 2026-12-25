#include "../decomp.h"

/* initializes locale-related globals; enumerates system locales and validates a flag set */
GAME_FN(0x5c9475, CDECLCALL, void, Locale_InitGlobals, (void)) {
    uint32_t len1, len2;

    len1 = CALL(Crt_StrLen, Locale_WantedLanguage);
    Locale_LanguageIsShort = (len1 == 3) ? 1 : 0;

    len2 = CALL(Crt_StrLen, Locale_WantedCountry);
    GAME_VAR(uint32_t, 0xa53a38) = 0;
    Locale_CountryIsShort = (len2 == 3) ? 1 : 0;

    if (Locale_LanguageIsShort != 0) {
        Locale_PrimaryLength = 2;
    } else {
        Locale_PrimaryLength = CALL(String_CountLeadingAlpha, Locale_WantedLanguage);
    }

    WIN32(EnumSystemLocalesA, AT_Locale_CheckLocale, 1);

    {
        uint32_t v = Locale_MatchState;
        if ((v & 0x100) == 0 || (v & 0x200) == 0 || (v & 7) == 0) {
            Locale_MatchState = 0;
        }
    }
}
