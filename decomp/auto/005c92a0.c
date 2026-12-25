#include "../decomp.h"

/* CRT __get_qualified_locale: resolves locale and codepage from a LC_ID-like struct */
GAME_FN(0x5c92a0, CDECLCALL, uint32_t, Locale_GetQualified, (char *id, uint16_t *outId, char *outName)) {
    uint32_t codePage;
    char *country;

    if (GAME_VAR(uint32_t, 0xa53a58) == 0) {
        if (CALL(System_IsWinNT) != 0) {
            GAME_VAR(uint32_t, 0xa53a58) = IMPORT(GetLocaleInfoA);
        } else {
            GAME_VAR(uint32_t, 0xa53a58) = AT_Locale_GetTableString;
        }
    }
    if (id != NULL) {
        GAME_VAR(char *, ADDR(Locale_WantedLanguage)) = id;
        if (*id != 0) {
            CALL(Locale_SearchStringTable, 0x5f18e0, 0x40, &Locale_WantedLanguage);
        }
        country = id + 0x40;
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
    codePage = CALL(Locale_GetCodePage, id + 0x80);
    if (codePage == 0)
        return 0;
    if (WIN32(IsValidCodePage, codePage & 0xffff) == 0)
        return 0;
    if (WIN32(IsValidLocale, GAME_VAR(uint32_t, 0xa53a38), 1) == 0)
        return 0;
    if (outId != NULL) {
        outId[0] = GAME_VAR(uint16_t, 0xa53a38);
        outId[1] = GAME_VAR(uint16_t, 0xa53a54);
        outId[2] = (uint16_t)codePage;
    }
    if (outName != NULL) {
        if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a38), 0x1001, outName, 0x40) == 0)
            return 0;
        if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a54), 0x1002, outName + 0x40, 0x40) == 0)
            return 0;
        CALL(Crt_IntToString, codePage, outName + 0x80, 10);
    }
    return 1;
}
