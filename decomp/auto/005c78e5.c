#include "../decomp.h"

/* CRT __crtLCMapStringA: LCMapString wrapper that works on both NT (wide) and 9x (ANSI) */
static uint16_t s_lcmap_buf1_5c78e5[0x10000];
static uint16_t s_lcmap_buf2_5c78e5[0x10000];

GAME_FN(0x5c78e5, CDECLCALL, int32_t, crtLCMapStringA_5c78e5, (uint32_t locale, uint32_t mapflags, const char *src, int32_t srclen, char *dst, int32_t dstlen, uint32_t codepage, int32_t bError)) {
    int32_t r, wlen, mlen;
    uint16_t *buf1, *buf2;

    if (GAME_VAR(int32_t, 0xa539f4) == 0) {
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da114), 0, 0x100, 0x5dde70, 1, 0, 0);
        if (r == 0) {
            r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da118), 0, 0x100, 0x5f3298, 1, 0, 0);
            if (r == 0) return 0;
            GAME_VAR(int32_t, 0xa539f4) = 2;
        } else {
            GAME_VAR(int32_t, 0xa539f4) = 1;
        }
    }
    if (srclen > 0) {
        srclen = (int32_t)CALL_CDECL(0x5cfa98, src, srclen);
    }
    if (GAME_VAR(int32_t, 0xa539f4) == 2) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da118), locale, mapflags, src, srclen, dst, dstlen);
    }
    if (GAME_VAR(int32_t, 0xa539f4) != 1) return 0;

    if (codepage == 0) codepage = GAME_VAR(uint32_t, 0xa539ec);
    wlen = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), codepage, (bError != 0 ? 8u : 0u) + 1u, src, srclen, 0, 0);
    if (wlen == 0) return 0;
    if ((uint32_t)wlen > 0x10000u) return 0;
    buf1 = s_lcmap_buf1_5c78e5;

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), codepage, 1, src, srclen, buf1, wlen) == 0) return 0;
    mlen = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, mapflags, buf1, wlen, 0, 0);
    if (mlen == 0) return 0;

    if (mapflags & 0x400) {
        if (dstlen == 0) return mlen;
        if (mlen > dstlen) return 0;
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, mapflags, buf1, wlen, dst, dstlen);
        if (r == 0) return 0;
        return mlen;
    }

    if ((uint32_t)mlen > 0x10000u) return 0;
    buf2 = s_lcmap_buf2_5c78e5;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, mapflags, buf1, wlen, buf2, mlen) == 0) return 0;
    if (dstlen == 0) {
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, buf2, mlen, 0, 0, 0, 0);
    } else {
        r = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, buf2, mlen, dst, dstlen, 0, 0);
    }
    if (r == 0) return 0;
    return r;
}
