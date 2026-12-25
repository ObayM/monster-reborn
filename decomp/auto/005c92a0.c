#include "../decomp.h"

/* CRT __get_qualified_locale: resolves locale/codepage from a LC_ID-like struct */
GAME_FN(0x5c92a0, CDECLCALL, uint32_t, GetQualifiedLocale_5c92a0, (char *param_1, uint16_t *param_2, char *param_3)) {
    uint32_t cp;
    char *p;

    if (GAME_VAR(uint32_t, 0xa53a58) == 0) {
        if (CALL(IsWinNT_5c99d1) != 0) {
            GAME_VAR(uint32_t, 0xa53a58) = GAME_VAR(uint32_t, 0x5da108);
        } else {
            GAME_VAR(uint32_t, 0xa53a58) = AT_Locale_GetTableString;
        }
    }
    if (param_1 != NULL) {
        GAME_VAR(char *, 0xa53a48) = param_1;
        if (*param_1 != 0) {
            CALL(BinarySearch_5c941d, 0x5f18e0, 0x40, 0xa53a48);
        }
        p = param_1 + 0x40;
        GAME_VAR(char *, 0xa53a4c) = p;
        if (p != NULL && *p != 0) {
            CALL(BinarySearch_5c941d, 0x5f1828, 0x16, 0xa53a4c);
            p = GAME_VAR(char *, 0xa53a4c);
        }
        GAME_VAR(uint32_t, 0xa53a50) = 0;
        {
            char *q = GAME_VAR(char *, 0xa53a48);
            if (q != NULL && *q != 0) {
                if (p != NULL && *p != 0) {
                    CALL(InitLocaleGlobals_5c9475);
                } else {
                    CALL(sub_5c9700);
                }
                goto done;
            }
            if (p != NULL && *p != 0) {
                CALL(InitLocaleInfo_5c9813);
                goto done;
            }
        }
    }
    CALL(InitLocale_5c98d0);
done:
    if (GAME_VAR(uint32_t, 0xa53a50) == 0) return 0;
    cp = CALL(sub_5c98ea, param_1 + 0x80);
    if (cp == 0) return 0;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da10c), cp & 0xffff) == 0) return 0;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da110), GAME_VAR(uint32_t, 0xa53a38), 1) == 0) return 0;
    if (param_2 != NULL) {
        param_2[0] = GAME_VAR(uint16_t, 0xa53a38);
        param_2[1] = GAME_VAR(uint16_t, 0xa53a54);
        param_2[2] = (uint16_t)cp;
    }
    if (param_3 != NULL) {
        if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a38), 0x1001, param_3, 0x40) == 0) return 0;
        if (CALL_STD(GAME_VAR(uint32_t, 0xa53a58), GAME_VAR(uint32_t, 0xa53a54), 0x1002, param_3 + 0x40, 0x40) == 0) return 0;
        CALL(Itoa_5c4e3b, cp, param_3 + 0x80, 10);
    }
    return 1;
}
