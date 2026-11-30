#include "../decomp.h"

/* Handles a played card/effect: picks target slots via helpers, then commits the action */
GAME_FN(0x5b6ff0, CDECLCALL, uint32_t, sub_5b6ff0, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t a = p1 & 1;
    uint32_t v = FIELD(uint16_t, (void *)0xa56434, (p2 + a * 849) * 4) & 0xfff;
    uint32_t r, A, B, idx, val, t, u;

    if (CALL_CDECL(0x570a70, p1) == 0) {
        p3 = 1;
    }
    r = CALL_CDECL(0x4026c0, v) & 0xffff;
    if (r == 0) {
        return 1;
    }
    if (r <= 4) {
        idx = CALL_CDECL(0x56a030, p1);
        CALL_CDECL(0x5ad740, p1, p2, idx, 0, (uint32_t)(p3 == 0));
        CALL_CDECL(0x579930, p1, 0x11, 1);
        return 1;
    }
    if (r <= 6) {
        uint32_t lo, hi;
        A = CALL_CDECL(0x5aece0, p1, 0xffffffff, v, 0);
        if (A == 0xffffffff) return 1;
        lo = A & 0xff;
        hi = (A >> 8) & 0xff;
        if (lo == p1) {
            if (CALL_CDECL(0x5b6e40, hi) != 0) {
                CALL_CDECL(0x5ad960, p1, hi);
                return 0;
            }
            if (CALL_CDECL(0x569e10, p1, hi) != 0) {
                idx = hi;
            } else {
                idx = CALL_CDECL(0x56a030, p1);
            }
        } else {
            idx = CALL_CDECL(0x56a030, p1);
        }
        if ((int32_t)idx < 0) return 1;
        val = (hi | (lo << 4)) | 0x80;
        CALL_CDECL(0x5ad740, p1, p2, idx, val, (uint32_t)(p3 == 0));
        CALL_CDECL(0x579930, p1, 0x11, 1);
        return 1;
    }

    A = CALL_CDECL(0x5aece0, p1, 0xffffffff, v, 0);
    B = CALL_CDECL(0x5aece0, p1, A, v, 0);
    if (A == 0xffffffff) return 1;
    if (B == 0xffffffff) return 1;
    {
        uint32_t aLo = A & 0xff, aHi = (A >> 8) & 0xff;
        uint32_t bLo = B & 0xff, bHi = (B >> 8) & 0xff;
        int done = 0;
        idx = aLo;
        if (p1 == aLo) {
            if (CALL_CDECL(0x5b6e40, aHi) != 0) {
                CALL_CDECL(0x5ad960, aLo, aHi);
                return 0;
            }
        }
        if (p1 == bLo) {
            if (CALL_CDECL(0x5b6e40, bHi) != 0) {
                CALL_CDECL(0x5ad960, bLo, bHi);
                return 0;
            }
        }
        if (aLo == p1) {
            idx = aHi;
            if (CALL_CDECL(0x569e10, p1, idx) != 0) done = 1;
        }
        if (!done) {
            if (bLo == p1) {
                idx = bHi;
                if (CALL_CDECL(0x569e10, p1, idx) != 0) done = 1;
            }
            if (!done) {
                idx = CALL_CDECL(0x56a030, p1);
            }
        }
        if ((int32_t)idx < 0) return 1;
        t = (uint8_t)(((uint8_t)(bLo | 0xf8) << 4) | bHi);
        u = (uint8_t)((uint8_t)(aLo | 0xf8) << 4);
        val = (t << 8) | u | aHi;
        CALL_CDECL(0x5ad740, p1, p2, idx, val, (uint32_t)(p3 == 0));
        CALL_CDECL(0x579930, p1, 0x11, 1);
    }
    return 1;
}
