#include "../decomp.h"

/* std::string-style substr(dest, pos, n): builds the substring into dest, sharing the buffer when it spans the whole string */
GAME_FN(0x421d20, THISCALL, uint32_t, String_Substr_421d20, (uint8_t *self, uint8_t *dest, uint32_t pos, uint32_t n)) {
    uint32_t cnt, lim, t, e;
    uint8_t *p;

    FIELD(uint8_t, dest, 0) = (uint8_t)(uint32_t)dest;
    FIELD(uint32_t, dest, 4) = 0;
    FIELD(uint32_t, dest, 8) = 0;
    FIELD(uint32_t, dest, 0xc) = 0;
    if (FIELD(uint32_t, self, 8) < pos) {
        CALL_CDECL(0x5c1d02);
    }
    cnt = FIELD(uint32_t, self, 8) - pos;
    if (n < cnt) cnt = n;

    if (dest == self) {
        lim = GAME_VAR(uint32_t, 0x5da354);
        cnt += pos;
        if (FIELD(uint32_t, dest, 8) < cnt) {
            CALL_CDECL(0x5c1d02);
        }
        CALL_THIS(0x404230, dest);
        t = FIELD(uint32_t, dest, 8) - cnt;
        if (t < lim) lim = t;
        if (lim != 0) {
            uint8_t *b = FIELD(uint8_t *, dest, 4);
            CALL_CDECL(0x5c38c0, b + cnt, b + cnt + lim, t - lim);
            e = FIELD(uint32_t, dest, 8) - lim;
            if (CALL_THIS(0x402980, dest, e, 0) & 0xff) {
                CALL_THIS(0x402960, dest, e);
            }
        }
        CALL_THIS(0x404230, dest);
        cnt = pos;
        t = FIELD(uint32_t, dest, 8);
        if (t < pos) cnt = t;
        if (cnt != 0) {
            uint8_t *b = FIELD(uint8_t *, dest, 4);
            CALL_CDECL(0x5c38c0, b, b + cnt, t - cnt);
            e = FIELD(uint32_t, dest, 8) - cnt;
            if (CALL_THIS(0x402980, dest, e, 0) & 0xff) {
                CALL_THIS(0x402960, dest, e);
            }
        }
        return (uint32_t)dest;
    }

    if (cnt != 0 && cnt == FIELD(uint32_t, self, 8)) {
        p = FIELD(uint8_t *, self, 4);
        if (p == 0) p = (uint8_t *)0x5da40c;
        if (p[-1] < 0xfe) {
            CALL_THIS(0x402850, dest, 1);
            p = FIELD(uint8_t *, self, 4);
            if (p == 0) p = (uint8_t *)0x5da40c;
            FIELD(uint8_t *, dest, 4) = p;
            FIELD(uint32_t, dest, 8) = FIELD(uint32_t, self, 8);
            FIELD(uint32_t, dest, 0xc) = FIELD(uint32_t, self, 0xc);
            p[-1] = (uint8_t)(p[-1] + 1);
            return (uint32_t)dest;
        }
    }
    if (CALL_THIS(0x402980, dest, cnt, 1) & 0xff) {
        uint8_t *s, *d;
        uint32_t i;
        p = FIELD(uint8_t *, self, 4);
        if (p == 0) p = (uint8_t *)0x5da40c;
        s = p + pos;
        d = FIELD(uint8_t *, dest, 4);
        for (i = 0; i < cnt; i++) d[i] = s[i];
        FIELD(uint32_t, dest, 8) = cnt;
        FIELD(uint8_t *, dest, 4)[cnt] = 0;
    }
    return (uint32_t)dest;
}
