#include "../decomp.h"

/* string assign(const string &other): other is the string subobject at this+4 */
GAME_FN(0x544f80, THISCALL, void, Str_Assign_544f80, (uint8_t *self, uint8_t *other)) {
    uint32_t npos = GAME_VAR(uint32_t, 0x5da354);
    uint8_t *s = self + 4;
    uint32_t olen = FIELD(uint32_t, other, 8);
    uint32_t n = olen;
    if (npos < n) n = npos;

    if (s == other) {
        if (FIELD(uint32_t, s, 8) < n) {
            CALL_CDECL(0x5c1d02);
        }
        CALL_THIS(0x404230, s);
        uint32_t rem = FIELD(uint32_t, s, 8) - n;
        uint32_t cnt = npos;
        if (rem < cnt) cnt = rem;
        if (cnt != 0) {
            uint32_t base = n + FIELD(uint32_t, s, 4);
            CALL_CDECL(0x5c38c0, base, base + cnt, rem - cnt);
            uint32_t newlen = FIELD(uint32_t, s, 8) - cnt;
            if ((uint8_t)CALL_THIS(0x402980, s, newlen, 0)) {
                CALL_THIS(0x402960, s, newlen);
            }
        }
        CALL_THIS(0x404230, s);
        return;
    }

    if (n != 0 && n == olen) {
        uint8_t *p = FIELD(uint8_t *, other, 4);
        if (p == NULL) p = (uint8_t *)0x5da40c;
        if (p[-1] < 0xfe) {
            uint8_t *old = FIELD(uint8_t *, s, 4);
            if (old != NULL) {
                uint8_t c = old[-1];
                if (c == 0 || c == 0xff) {
                    CALL_CDECL(0x54a2d0, old - 1);
                } else {
                    old[-1] = (uint8_t)(c - 1);
                }
            }
            FIELD(uint32_t, s, 4) = 0;
            FIELD(uint32_t, s, 8) = 0;
            FIELD(uint32_t, s, 0xc) = 0;
            p = FIELD(uint8_t *, other, 4);
            if (p == NULL) p = (uint8_t *)0x5da40c;
            FIELD(uint8_t *, s, 4) = p;
            FIELD(uint32_t, s, 8) = FIELD(uint32_t, other, 8);
            FIELD(uint32_t, s, 0xc) = FIELD(uint32_t, other, 0xc);
            uint8_t c = p[-1];
            p[-1] = (uint8_t)(c + 1);
            return;
        }
    }

    if ((uint8_t)CALL_THIS(0x402980, s, n, 1)) {
        uint8_t *src = FIELD(uint8_t *, other, 4);
        if (src == NULL) src = (uint8_t *)0x5da40c;
        uint8_t *dst = FIELD(uint8_t *, s, 4);
        for (uint32_t i = 0; i < n; i++) dst[i] = src[i];
        uint8_t *buf = FIELD(uint8_t *, s, 4);
        FIELD(uint32_t, s, 8) = n;
        buf[n] = 0;
    }
}
