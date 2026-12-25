#include "../decomp.h"

/* CRT code-page setup (setSBCS-style): rebuilds the single-byte ctype/case tables for the current code page */
GAME_FN(0x5c8edb, CDECLCALL, uint32_t, Locale_BuildCtypeTables, (void)) {
    uint8_t cpinfo[0x14];
    uint16_t *tab14;
    uint16_t *tab10;
    uint8_t *bytes;
    uint16_t *wide;

    bytes = NULL;
    wide = NULL;
    if (Locale_CtypeId == 0) {
        Ctype_Table = 0x5f0ff2;
        GAME_VAR(uint32_t, 0x5f0fec) = 0x5f0ff2;
        CALL(Crt_Free, GAME_VAR(uint32_t, 0xa53a0c));
        CALL(Crt_Free, GAME_VAR(uint32_t, 0xa53a10));
        GAME_VAR(uint32_t, 0xa53a0c) = 0;
        GAME_VAR(uint32_t, 0xa53a10) = 0;
        return 0;
    }
    if (Locale_CodePage == 0) {
        if (CALL(Locale_ReadSetting, 0, GAME_VAR(uint16_t, 0xa53a20), 0x1004, &Locale_CodePage) != 0) goto fail;
    }
    tab14 = (uint16_t *)CALL(Crt_Malloc, 0x202);
    tab10 = (uint16_t *)CALL(Crt_Malloc, 0x202);
    bytes = (uint8_t *)CALL(Crt_Malloc, 0x101);
    wide = (uint16_t *)CALL(Crt_Malloc, 0x202);
    if (tab14 == NULL || tab10 == NULL || bytes == NULL || wide == NULL) goto fail;

    for (int32_t i = 0; i < 0x100; i++) bytes[i] = (uint8_t)i;
    if (WIN32(GetCPInfo, Locale_CodePage, cpinfo) == 0) goto fail;
    if (*(uint32_t *)cpinfo > 2) goto fail;  /* MaxCharSize: (uint16_t) at +0 per movzx, upper half zero */
    Locale_MaxCharBytes = (int32_t)*(uint16_t *)cpinfo;
    if (Locale_MaxCharBytes > 1 && cpinfo[6] != 0) {
        uint8_t *p = &cpinfo[7];
        while (*p != 0) {
            int32_t c = p[-1];
            int32_t e = *p;
            while (c <= e) {
                bytes[c] = 0;
                c++;
                e = *p;
            }
            p += 2;
            if (p[-1] == 0) break;
        }
    }
    if (CALL(Crt_GetStringTypeA, 1, bytes, 0x100, tab14 + 1, 0, 0, 0) == 0) goto fail;
    tab14[0] = 0;
    for (int32_t i = 0; i < 0x100; i++) wide[i] = (uint16_t)i;
    if (CALL(CRT_GetStringTypeW, 1, wide, 0x100, tab10 + 1, 0, 0) == 0) goto fail;
    tab10[0] = 0;
    if (Locale_MaxCharBytes > 1 && cpinfo[6] != 0) {
        uint8_t *p = &cpinfo[7];
        while (*p != 0) {
            int32_t c = p[-1];
            if (c <= (int32_t)*p) {
                uint16_t *w = tab14 + c + 1;
                do {
                    *w = 0x8000;
                    c++;
                    w++;
                } while (c <= (int32_t)*p);
            }
            p += 2;
            if (p[-1] == 0) break;
        }
    }
    GAME_VAR(uint32_t, 0x5f0fec) = (uint32_t)(tab10 + 1);
    Ctype_Table = (uint32_t)(tab14 + 1);
    if (GAME_VAR(uint32_t, 0xa53a0c) != 0) CALL(Crt_Free, GAME_VAR(uint32_t, 0xa53a0c));
    GAME_VAR(uint32_t, 0xa53a0c) = (uint32_t)tab14;
    if (GAME_VAR(uint32_t, 0xa53a10) != 0) CALL(Crt_Free, GAME_VAR(uint32_t, 0xa53a10));
    GAME_VAR(uint32_t, 0xa53a10) = (uint32_t)tab10;
    CALL(Crt_Free, (uint32_t)bytes);
    CALL(Crt_Free, (uint32_t)wide);
    return 0;

fail:
    CALL(Crt_Free, (uint32_t)tab14);
    CALL(Crt_Free, (uint32_t)tab10);
    CALL(Crt_Free, (uint32_t)bytes);
    CALL(Crt_Free, (uint32_t)wide);
    return 1;
}
