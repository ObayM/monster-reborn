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

/* converts a string, replacing digit-escape sequences and newlines (<BR>) via the string replace helper; result built into out */
GAME_FN(0x5bf590, CDECLCALL, uint8_t *, sub_5bf590, (uint8_t *out, uint32_t arg)) {
    TmpStr loc;
    char *s = (char *)arg;
    uint32_t n, pos, i;
    const char *p;

    if ((arg & 0xfffe0000) == 0)
        s = (char *)CALL_CDECL(0x402560, arg);
    if (CALL_CDECL(0x5c5e20, s, 0x5efd40, 2) == 0)
        s += 2;

    CALL_THIS(0x402850, &loc, 0);
    loc.c = (uint8_t)arg;
    n = slen_5bf590(s);
    if ((uint8_t)CALL_THIS(0x402980, &loc, n, 1) != 0) {
        char *d = loc.ptr;
        for (i = 0; i < n; i++) d[i] = s[i];
        CALL_THIS(0x402960, &loc, n);
    }

    pos = GAME_VAR(uint32_t, 0x5da354);
    for (;;) {
        pos = CALL_THIS(0x4220c0, &loc, 0x5efd3c, pos, slen_5bf590((const char *)0x5efd3c));
        if (pos == GAME_VAR(uint32_t, 0x5da354)) break;
        if (loc.len < pos + 1 || loc.ptr == 0) {
            p = (const char *)0x5da40c;
        } else {
            CALL_THIS(0x44ee30, &loc);
            p = loc.ptr + pos + 1;
        }
        {
            int32_t c = (int32_t)(int8_t)*p;
            if (c >= 0x30 && c <= 0x39) {
                char *s2 = GAME_VAR(char *, 0x5dd9ac + c * 4);
                CALL_THIS(0x5bfcf0, &loc, pos, 2, s2, slen_5bf590(s2));
            }
        }
        pos = pos - (pos != 0);
    }

    for (;;) {
        pos = CALL_THIS(0x4220c0, &loc, 0x5ec804, pos, slen_5bf590((const char *)0x5ec804));
        if (pos == GAME_VAR(uint32_t, 0x5da354)) break;
        {
            int doRep = 1;
            uint16_t r16 = (uint16_t)CALL_CDECL(0x5be130);
            if (r16 == 0) {
                const char *q;
                const char *a;
                uint32_t l = loc.len;
                if (l < pos || loc.ptr == 0) {
                    q = (const char *)0x5da40c;
                } else {
                    uint8_t cl = (uint8_t)loc.ptr[-1];
                    if (cl != 0 && cl != 0xff)
                        CALL_THIS(0x402980, &loc, l, 0);
                    if (loc.ptr)
                        loc.ptr[-1] = (char)0xff;
                    q = loc.ptr + pos;
                }
                a = loc.ptr;
                if (a == 0) a = (const char *)0x5da40c;
                if (CALL_CDECL(0x5c5dbb, a, q) != 0)
                    doRep = 0;
            }
            if (doRep)
                CALL_THIS(0x5bfcf0, &loc, pos, 1, 0x5eb5d8, slen_5bf590((const char *)0x5eb5d8));
        }
        pos = pos - (pos != 0);
    }

    out[0] = loc.c;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL_THIS(0x403f40, out, &loc, 0, GAME_VAR(uint32_t, 0x5da354));
    if (loc.ptr != 0) {
        uint8_t cl = (uint8_t)loc.ptr[-1];
        if (cl != 0 && cl != 0xff) {
            loc.ptr[-1] = (char)(cl - 1);
            return out;
        }
        CALL_CDECL(0x54a2d0, loc.ptr - 1);
    }
    return out;
}
