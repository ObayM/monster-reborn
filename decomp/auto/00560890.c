#include "../decomp.h"

static void divmod10_560890(uint32_t lo, uint32_t hi, uint32_t *qlo, uint32_t *qhi) {
    uint32_t r = hi % 10;
    uint32_t t, q1, q0;
    *qhi = hi / 10;
    t = (r << 16) | (lo >> 16);
    q1 = t / 10; r = t % 10;
    t = (r << 16) | (lo & 0xffff);
    q0 = t / 10;
    *qlo = (q1 << 16) | q0;
}

/* appends/assigns the decimal text of a signed 64-bit integer (lo, hi) into a string object */
GAME_FN(0x560890, CDECLCALL, void, Int64_ToString_560890, (uint32_t lo, uint32_t hi, uint32_t *str)) {
    uint32_t tmp1[4];
    uint32_t tmp2[4];
    uint32_t npos = GAME_VAR(uint32_t, 0x5da354);
    uint32_t neg;
    uint32_t len, n;
    uint8_t *p;

    if (lo == 0 && hi == 0) {
        const uint8_t *s = (const uint8_t *)0x5eceb4;
        uint32_t l = 0, i;
        while (s[l]) l++;
        if ((uint8_t)CALL_THIS(0x402980, str, l, 1) != 0) {
            uint8_t *d = (uint8_t *)str[1];
            for (i = 0; i < l; i++) d[i] = s[i];
            str[2] = l;
            ((uint8_t *)str[1])[l] = 0;
        }
        return;
    }

    if ((int32_t)hi < 0) {
        uint32_t c = (lo != 0);
        lo = (uint32_t)(0 - lo);
        hi = (uint32_t)(0 - (hi + c));
        neg = 1;
    } else {
        neg = 0;
    }

    p = (uint8_t *)str[1];
    if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
        uint32_t l = 0;
        CALL_THIS(0x402850, str, 1);
        while (p[l]) l++;
        CALL_THIS(0x412b10, str, p, l);
    }

    len = str[2];
    n = npos;
    if (len < n) n = len;
    if (n != 0) {
        uint8_t *b = (uint8_t *)str[1];
        uint32_t rest;
        CALL_CDECL(0x5c38c0, b, b + n, len - n);
        rest = str[2] - n;
        if ((uint8_t)CALL_THIS(0x402980, str, rest, 0) != 0) {
            CALL_THIS(0x402960, str, rest);
        }
    }

    while ((lo | hi) != 0) {
        uint32_t d = CALL_STD(0x5c5bc0, lo, hi, 10, 0);
        uint32_t r = CALL_CDECL(0x560c30, tmp1, d + 0x30, str);
        uint32_t nlo, nhi;
        CALL_THIS(0x403f40, str, r, 0, GAME_VAR(uint32_t, 0x5da354));
        CALL_THIS(0x402850, tmp1, 1);
        divmod10_560890(lo, hi, &nlo, &nhi);
        lo = nlo;
        hi = nhi;
    }

    if (neg & 0xff) {
        uint32_t r = CALL_CDECL(0x560c30, tmp2, 0x2d, str);
        uint8_t *q;
        CALL_THIS(0x403f40, str, r, 0, GAME_VAR(uint32_t, 0x5da354));
        q = (uint8_t *)tmp2[1];
        if (q != 0) {
            uint8_t *h = q - 1;
            uint8_t c = *h;
            if (c != 0 && c != 0xff) {
                *h = (uint8_t)(c - 1);
                return;
            }
            CALL_CDECL(0x54a2d0, h);
        }
    }
}
