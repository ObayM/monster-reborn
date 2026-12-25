#include "../decomp.h"

/* the C library's LCMapStringA: goes through the wide version where the system has one */
GAME_FN(0x5c78e5, CDECLCALL, int, crtLCMapStringA_5c78e5, (uint32_t locale, uint32_t flags, const char *text, int length, char *out, int out_length, uint32_t codepage, int strict)) {
    int *mode = &GAME_VAR(int, 0xa539f4);
    if (*mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da114), 0, 0x100, 0x5dde70, 1, 0, 0)) *mode = 1;
        else if (CALL_STD(GAME_VAR(uint32_t, 0x5da118), 0, 0x100, 0x5f3298, 1, 0, 0)) *mode = 2;
        else return 0;
    }
    if (length > 0) length = CALL(strnlen_5cfa98, text, length);
    if (*mode == 2) return CALL_STD(GAME_VAR(uint32_t, 0x5da118), locale, flags, text, length, out, out_length);
    if (*mode != 1) return 0;

    if (codepage == 0) codepage = GAME_VAR(uint32_t, 0xa539ec);
    int wide_length = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), codepage, strict ? 9 : 1, text, length, 0, 0);
    if (!wide_length) return 0;
    uint16_t *wide = __builtin_alloca((wide_length * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), codepage, 1, text, length, wide, wide_length)) return 0;
    int mapped_length = CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, flags, wide, wide_length, 0, 0);
    if (!mapped_length) return 0;

    if (flags & 0x400) {   /* a sort key comes out as bytes */
        if (!out_length) return mapped_length;
        if (mapped_length > out_length) return 0;
        return CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, flags, wide, wide_length, out, out_length) ? mapped_length : 0;
    }
    uint16_t *mapped = __builtin_alloca((mapped_length * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, 0x5da114), locale, flags, wide, wide_length, mapped, mapped_length)) return 0;
    if (!out_length) out = 0;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, mapped, mapped_length, out, out_length, 0, 0);
}
