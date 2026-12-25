#include "../decomp.h"

/* EnumSystemLocales callback: matches a locale's country and language with the wanted ones. */
GAME_FN(0x5c94fc, STDCALL, uint32_t, Locale_CheckLocale, (uint32_t locale_text)) {
    uint8_t name[0x78];
    uint32_t locale_id;
    uint32_t info_type;
    uint32_t got;
    uint32_t prefix_length;

    locale_id = CALL(String_HexToInt, locale_text);

    info_type = (((0u - (uint32_t)(Locale_CountryIsShort != 0)) & 0xfffff005) + 0x1002);
    got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
    if (got == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedCountry, (uint32_t)name) == 0) {
        info_type = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002) + 0x1001);
        got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
        if (got == 0) {
            Locale_MatchState = 0;
            return 1;
        }
        if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)name) == 0) {
            Locale_MatchState |= 0x304;
            Locale_MatchedLocaleId = locale_id;
            Locale_PrimaryMatchId = locale_id;
        } else if ((Locale_MatchState & 2) == 0) {
            prefix_length = Locale_PrimaryLength;
            if (prefix_length == 0 ||
                CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)name, prefix_length) != 0) {
                if ((Locale_MatchState & 1) == 0) {
                    if (CALL(Locale_IsNotInLangTable, locale_id) != 0) {
                        Locale_MatchState |= 1;
                        Locale_MatchedLocaleId = locale_id;
                    }
                }
            } else {
                Locale_MatchState |= 2;
                Locale_MatchedLocaleId = locale_id;
                if (CALL(Crt_StrLen, Locale_WantedLanguage) == Locale_PrimaryLength) {
                    Locale_PrimaryMatchId = locale_id;
                }
            }
        }
    }

    if ((Locale_MatchState & 0x300) == 0x300) {
        goto done;
    }

    info_type = (((0u - (uint32_t)(Locale_LanguageIsShort != 0)) & 0xfffff002) + 0x1001);
    got = CALL_STD(Locale_GetInfoProc, locale_id, info_type, (uint32_t)name, 0x78);
    if (got == 0) {
        Locale_MatchState = 0;
        return 1;
    }

    if (CALL(Crt_StrCompareNoCase, Locale_WantedLanguage, (uint32_t)name) == 0) {
        Locale_MatchState |= 0x200;
        if (Locale_LanguageIsShort != 0) {
            goto country_found;
        }
        if (Locale_PrimaryLength == 0) {
            goto country_found;
        }
        if (CALL(Crt_StrLen, Locale_WantedLanguage) != Locale_PrimaryLength) {
            goto country_found;
        }
        if (CALL(Locale_CheckCodePage, locale_id, 1) == 0) {
            goto done;
        }
    } else {
        if (Locale_LanguageIsShort != 0) {
            goto done;
        }
        if (Locale_PrimaryLength == 0) {
            goto done;
        }
        if (CALL(Crt_StrNCompareNoCase, Locale_WantedLanguage, (uint32_t)name, Locale_PrimaryLength) != 0) {
            goto done;
        }
        if (CALL(Locale_CheckCodePage, locale_id, 0) == 0) {
            goto done;
        }
    }

country_found:
    Locale_MatchState |= 0x100;
    if (Locale_PrimaryMatchId == 0) {
        Locale_PrimaryMatchId = locale_id;
    }

done:
    return ((~Locale_MatchState) >> 2) & 1;
}
