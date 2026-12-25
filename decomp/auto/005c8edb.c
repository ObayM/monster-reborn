#include "../decomp.h"

/* CRT code-page setup (setSBCS-style): rebuilds the single-byte ctype/case tables for the current code page */
GAME_FN(0x5c8edb, CDECLCALL, uint32_t, SetMbcpTables_5c8edb, (void)) {
    uint8_t cpinfo[0x14];
    uint32_t ret;
    uint16_t *tab14;   /* ebp-0x10 */
    uint16_t *tab10;   /* ebp-0x0c */
    uint8_t *bytes;    /* ebp-0x04 */
    uint16_t *wide;    /* ebp-0x08 */
    uint32_t t;

    bytes = NULL;
    wide = NULL;
    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        GAME_VAR(uint32_t, 0x5f0fe8) = 0x5f0ff2;
        GAME_VAR(uint32_t, 0x5f0fec) = 0x5f0ff2;
        CALL(CrtFree_5c50aa, GAME_VAR(uint32_t, 0xa53a0c));
        CALL(CrtFree_5c50aa, GAME_VAR(uint32_t, 0xa53a10));
        GAME_VAR(uint32_t, 0xa53a0c) = 0;
        GAME_VAR(uint32_t, 0xa53a10) = 0;
        return 0;
    }
    if (GAME_VAR(uint32_t, 0xa539ec) == 0) {
        t = CALL(sub_5cd816, 0, (uint32_t)GAME_VAR(uint16_t, 0xa53a20), 0x1004, 0xa539ec);
        if (t != 0) goto fail;
    }
    tab14 = (uint16_t *)CALL(malloc_5c5b32, 0x202);
    tab10 = (uint16_t *)CALL(malloc_5c5b32, 0x202);
    bytes = (uint8_t *)CALL(malloc_5c5b32, 0x101);
    wide = (uint16_t *)CALL(malloc_5c5b32, 0x202);
    if (tab14 == NULL || tab10 == NULL || bytes == NULL || wide == NULL) goto fail;

    {
        int32_t i;
        for (i = 0; i < 0x100; i++) bytes[i] = (uint8_t)i;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da160), GAME_VAR(uint32_t, 0xa539ec), (uint32_t)cpinfo) == 0) goto fail;
    if (*(uint32_t *)cpinfo > 2) goto fail;  /* MaxCharSize: (uint16_t) at +0 per movzx, upper half zero */
    GAME_VAR(int32_t, 0x5f11f4) = (int32_t)*(uint16_t *)cpinfo;
    if (GAME_VAR(int32_t, 0x5f11f4) > 1 && cpinfo[6] != 0) {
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
    if (CALL(GetStringTypeA_5cb181, 1, (uint32_t)bytes, 0x100, (uint32_t)(tab14 + 1), 0, 0, 0) == 0) goto fail;
    tab14[0] = 0;
    {
        int32_t i;
        uint16_t *q = wide;
        for (i = 0; i < 0x100; i++) { *q = (uint16_t)i; q++; }
    }
    if (CALL(crtGetStringTypeW_5cd94e, 1, (uint32_t)wide, 0x100, (uint32_t)(tab10 + 1), 0, 0) == 0) goto fail;
    tab10[0] = 0;
    if (GAME_VAR(int32_t, 0x5f11f4) > 1 && cpinfo[6] != 0) {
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
    GAME_VAR(uint32_t, 0x5f0fe8) = (uint32_t)(tab14 + 1);
    if (GAME_VAR(uint32_t, 0xa53a0c) != 0) CALL(CrtFree_5c50aa, GAME_VAR(uint32_t, 0xa53a0c));
    GAME_VAR(uint32_t, 0xa53a0c) = (uint32_t)tab14;
    if (GAME_VAR(uint32_t, 0xa53a10) != 0) CALL(CrtFree_5c50aa, GAME_VAR(uint32_t, 0xa53a10));
    GAME_VAR(uint32_t, 0xa53a10) = (uint32_t)tab10;
    ret = 0;
    goto done;
fail:
    CALL(CrtFree_5c50aa, (uint32_t)tab14);
    CALL(CrtFree_5c50aa, (uint32_t)tab10);
    ret = 1;
done:
    CALL(CrtFree_5c50aa, (uint32_t)bytes);
    CALL(CrtFree_5c50aa, (uint32_t)wide);
    return ret;
}
