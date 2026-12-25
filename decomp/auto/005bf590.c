#include "../decomp.h"

typedef struct TmpStr {
    uint8_t c;      /* 0x00 */
    char *ptr;      /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, ptr) == 4 && offsetof(TmpStr, len) == 8, "TmpStr");

static uint32_t slen_5bf590(const char *s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

GAME_FN(0x5bf590, CDECLCALL, uint8_t *, Dialog_FormatText, (uint8_t *out, uint32_t arg)) {
    TmpStr loc;
    char *s = (char *)arg;
    uint32_t n, pos, i;
    const char *p;

    if ((arg & 0xfffe0000) == 0)
        s = (char *)CALL(Dialog_Text, arg);
    if (CALL(Crt_StrNCompare, s, ADDR(Dialog_TextPrefix), 2) == 0)
        s += 2;

    loc.c = (uint8_t)arg;
    CALL(String_Tidy, &loc, 0);
    n = slen_5bf590(s);
    if ((uint8_t)CALL(String_Reserve, &loc, n, 1) != 0) {
        char *d = loc.ptr;
        for (i = 0; i < n; i++) d[i] = s[i];
        CALL(String_SetLength, &loc, n);
    }

    pos = String_NoPosition;
    for (;;) {
        pos = CALL(String_RFind, &loc, ADDR(Dialog_AtSign), pos, slen_5bf590((const char *)ADDR(Dialog_AtSign)));
        if (pos == String_NoPosition) break;
        if (loc.len < pos + 1 || loc.ptr == 0) {
            p = (const char *)ADDR(String_Empty);
        } else {
            CALL(String_Freeze, &loc);
            p = loc.ptr + pos + 1;
        }
        {
            int32_t c = (int32_t)(int8_t)*p;
            if (c >= 0x30 && c <= 0x39) {
                char *s2 = GAME_VAR(char *, ADDR(Dialog_DigitStrings) + c * 4);
                CALL(String_Replace, &loc, pos, 2, s2, slen_5bf590(s2));
            }
        }
        pos = pos - (pos != 0);
    }

    for (;;) {
        pos = CALL(String_RFind, &loc, ADDR(Text_Newline), pos, slen_5bf590((const char *)ADDR(Text_Newline)));
        if (pos == String_NoPosition) break;
        {
            int doRep = 1;
            uint16_t r16 = (uint16_t)CALL(Language_Get);
            if (r16 == 0) {
                const char *q;
                const char *a;
                uint32_t l = loc.len;
                if (l < pos || loc.ptr == 0) {
                    q = (const char *)ADDR(String_Empty);
                } else {
                    uint8_t cl = (uint8_t)loc.ptr[-1];
                    if (cl != 0 && cl != 0xff)
                        CALL(String_Reserve, &loc, l, 0);
                    if (loc.ptr)
                        loc.ptr[-1] = (char)0xff;
                    q = loc.ptr + pos;
                }
                a = loc.ptr;
                if (a == 0) a = (const char *)ADDR(String_Empty);
                if (CALL(Mbs_ValidateRange, a, q) != 0)
                    doRep = 0;
            }
            if (doRep)
                CALL(String_Replace, &loc, pos, 1, STR(0x5eb5d8, "<BR>"), slen_5bf590((const char *)STR(0x5eb5d8, "<BR>")));
        }
        pos = pos - (pos != 0);
    }

    out[0] = loc.c;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, &loc, 0, String_NoPosition);
    if (loc.ptr != 0) {
        uint8_t cl = (uint8_t)loc.ptr[-1];
        if (cl != 0 && cl != 0xff) {
            loc.ptr[-1] = (char)(cl - 1);
            return out;
        }
        CALL(Mem_Free, loc.ptr - 1);
    }
    return out;
}
