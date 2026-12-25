#include "../decomp.h"

/* CRT __get_qualified_locale: resolves locale/codepage from a LC_ID-like struct */
GAME_FN(0x5c92a0, CDECLCALL, uint32_t, Locale_GetQualified, (char *param_1, uint16_t *param_2, char *param_3)) {
    uint32_t cp;
    char *p;

    if (Locale_GetInfoProc == 0) {
        if (CALL(System_IsWinNT) != 0) {
            Locale_GetInfoProc = IMPORT(GetLocaleInfoA);
        } else {
            Locale_GetInfoProc = AT_Locale_GetTableString;
        }
    }
    if (param_1 != NULL) {
        GAME_VAR(char *, ADDR(Locale_WantedLanguage)) = param_1;
        if (*param_1 != 0) {
            CALL(Locale_SearchStringTable, ADDR(Locale_LanguageTable), 0x40, ADDR(Locale_WantedLanguage));
        }
        p = param_1 + 0x40;
        GAME_VAR(char *, ADDR(Locale_WantedCountry)) = p;
        if (p != NULL && *p != 0) {
            CALL(Locale_SearchStringTable, ADDR(Locale_CountryTable), 0x16, ADDR(Locale_WantedCountry));
            p = GAME_VAR(char *, ADDR(Locale_WantedCountry));
        }
        Locale_MatchState = 0;
        {
            char *q = GAME_VAR(char *, ADDR(Locale_WantedLanguage));
            if (q != NULL && *q != 0) {
                if (p != NULL && *p != 0) {
                    CALL(Locale_InitGlobals);
                } else {
                    CALL(Locale_InitPrimary);
                }
                goto done;
            }
            if (p != NULL && *p != 0) {
                CALL(Locale_InitSecondary);
                goto done;
            }
        }
    }
    CALL(Locale_SetUserDefault);
done:
    if (Locale_MatchState == 0) return 0;
    cp = CALL(Locale_GetCodePage, param_1 + 0x80);
    if (cp == 0) return 0;
    if (WIN32(IsValidCodePage, cp & 0xffff) == 0) return 0;
    if (WIN32(IsValidLocale, Locale_PrimaryMatchId, 1) == 0) return 0;
    if (param_2 != NULL) {
        param_2[0] = GAME_VAR(uint16_t, ADDR(Locale_PrimaryMatchId));
        param_2[1] = GAME_VAR(uint16_t, ADDR(Locale_MatchedLocaleId));
        param_2[2] = (uint16_t)cp;
    }
    if (param_3 != NULL) {
        if (CALL_STD(Locale_GetInfoProc, Locale_PrimaryMatchId, 0x1001, param_3, 0x40) == 0) return 0;
        if (CALL_STD(Locale_GetInfoProc, Locale_MatchedLocaleId, 0x1002, param_3 + 0x40, 0x40) == 0) return 0;
        CALL(Crt_IntToString, cp, param_3 + 0x80, 10);
    }
    return 1;
}
