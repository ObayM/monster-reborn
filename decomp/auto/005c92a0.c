#include "../decomp.h"

/* the CRT's LC_STRINGS, three names one after another */
typedef struct {
    char language[0x40], country[0x40], codepage[0x40];
} LocaleStrings;

/* CRT __get_qualified_locale: resolves locale and codepage from a LC_ID-like struct */
GAME_FN(0x5c92a0, CDECLCALL, uint32_t, Locale_GetQualified, (char *id, uint16_t *outId, char *outName)) {
    uint32_t codePage;
    char *country;

    if (Locale_GetInfoProc == 0) {
        if (CALL(System_IsWinNT) != 0) {
            Locale_GetInfoProc = IMPORT(GetLocaleInfoA);
        } else {
            Locale_GetInfoProc = AT_Locale_GetTableString;
        }
    }
    if (id != NULL) {
        GAME_VAR(char *, ADDR(Locale_WantedLanguage)) = id;
        if (*id != 0) {
            CALL(Locale_SearchStringTable, 0x5f18e0, 0x40, &Locale_WantedLanguage);
        }
        country = ((LocaleStrings *)id)->country;
        GAME_VAR(char *, ADDR(Locale_WantedCountry)) = country;
        if (country != NULL && *country != 0) {
            CALL(Locale_SearchStringTable, 0x5f1828, 0x16, &Locale_WantedCountry);
            country = GAME_VAR(char *, ADDR(Locale_WantedCountry));
        }
        Locale_MatchState = 0;
        {
            char *language = GAME_VAR(char *, ADDR(Locale_WantedLanguage));
            if (language != NULL && *language != 0) {
                if (country != NULL && *country != 0) {
                    CALL(Locale_InitGlobals);
                } else {
                    CALL(Locale_InitPrimary);
                }
                goto done;
            }
            if (country != NULL && *country != 0) {
                CALL(Locale_InitSecondary);
                goto done;
            }
        }
    }
    CALL(Locale_SetUserDefault);
done:
    if (Locale_MatchState == 0)
        return 0;
    codePage = CALL(Locale_GetCodePage, ((LocaleStrings *)id)->codepage);
    if (codePage == 0)
        return 0;
    if (WIN32(IsValidCodePage, codePage & 0xffff) == 0)
        return 0;
    if (WIN32(IsValidLocale, Locale_PrimaryMatchId, 1) == 0)
        return 0;
    if (outId != NULL) {
        outId[0] = GAME_VAR(uint16_t, ADDR(Locale_PrimaryMatchId));
        outId[1] = GAME_VAR(uint16_t, ADDR(Locale_MatchedLocaleId));
        outId[2] = (uint16_t)codePage;
    }
    if (outName != NULL) {
        if (CALL_STD(Locale_GetInfoProc, Locale_PrimaryMatchId, 0x1001, outName, 0x40) == 0)
            return 0;
        if (CALL_STD(Locale_GetInfoProc, Locale_MatchedLocaleId, 0x1002, ((LocaleStrings *)outName)->country,
            0x40) == 0)
            return 0;
        CALL(Crt_IntToString, codePage, ((LocaleStrings *)outName)->codepage, 10);
    }
    return 1;
}
