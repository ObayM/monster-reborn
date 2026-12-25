#include "../decomp.h"

/* operator+(const string&, const char*): builds a temp copy of src, appends str, copy-constructs the result into dst, releases the temp */
GAME_FN(0x404300, CDECLCALL, uint32_t, String_ConcatCStr_404300, (uint8_t *dst, uint8_t *src, const char *str)) {
    uint32_t loc[4];
    uint32_t n, newlen;
    const char *p;

    FIELD(uint8_t, loc, 0) = *src;
    loc[1] = 0;
    loc[2] = 0;
    loc[3] = 0;
    CALL(String_AssignSub, loc, src, 0, GAME_VAR(uint32_t, String_NoPosition));

    p = str;
    while (*p) p++;
    n = (uint32_t)(p - str);
    if (0xffffffffu - loc[2] <= n) {
        CALL(Xlen_5c1ad6);
    }
    if (n > 0) {
        newlen = loc[2] + n;
        if ((uint8_t)CALL(StrBuf_Reserve, loc, newlen, 0)) {
            uint8_t *d = (uint8_t *)(loc[1] + loc[2]);
            uint32_t i;
            for (i = 0; i < n; i++) d[i] = (uint8_t)str[i];
            loc[2] = newlen;
            FIELD(uint8_t, (uint8_t *)loc[1], newlen) = 0;
        }
    }
    FIELD(uint8_t, dst, 0) = FIELD(uint8_t, loc, 0);
    FIELD(uint32_t, dst, 4) = 0;
    FIELD(uint32_t, dst, 8) = 0;
    FIELD(uint32_t, dst, 0xc) = 0;
    CALL(String_AssignSub, dst, loc, 0, GAME_VAR(uint32_t, String_NoPosition));

    if (loc[1] != 0) {
        uint8_t *cnt = (uint8_t *)(loc[1] - 1);
        uint8_t c = *cnt;
        if (c != 0 && c != 0xff) {
            *cnt = (uint8_t)(c - 1);
            return (uint32_t)dst;
        }
        CALL(Mem_Free, cnt);
    }
    return (uint32_t)dst;
}
