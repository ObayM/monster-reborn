#include "../decomp.h"

/* whether the text starts with one of the first halves in the code page's table of ranges */
static int is_first_half_5cf81b(const uint8_t *ranges, const uint8_t *text)
{
    for (; ranges[0] && ranges[1]; ranges += 2)
        if (*text >= ranges[0] && *text <= ranges[1]) return 1;
    return 0;
}

/* the C library's CompareStringA: goes through the wide version where the system has one.
 * Answers 1 for less, 2 for equal, 3 for greater, 0 for an error */
GAME_FN(0x5cf81b, CDECLCALL, int, crtCompareStringA_5cf81b, (uint32_t locale, uint32_t flags, const uint8_t *a, int a_length, const uint8_t *b, int b_length, uint32_t codepage)) {
    int *mode = &GAME_VAR(int, 0xa53cac);
    if (*mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da09c), 0, 0, 0x5dde70, 1, 0x5dde70, 1)) *mode = 1;
        else if (CALL_STD(GAME_VAR(uint32_t, 0x5da0a0), 0, 0, 0x5f3298, 1, 0x5f3298, 1)) *mode = 2;
        else return 0;
    }
    if (a_length > 0) a_length = CALL(strnlen_5cfa98, a, a_length);
    if (b_length > 0) b_length = CALL(strnlen_5cfa98, b, b_length);
    if (*mode == 2) return CALL_STD(GAME_VAR(uint32_t, 0x5da0a0), locale, flags, a, a_length, b, b_length);
    if (*mode != 1) return 0;
    if (codepage == 0) codepage = GAME_VAR(uint32_t, 0xa539ec);

    if (a_length == 0 || b_length == 0) {
        if (a_length == b_length) return 2;
        if (b_length > 1) return 1;
        if (a_length > 1) return 3;
        /* one single byte against nothing: half a character counts as nothing */
        struct { uint32_t max_size; uint8_t unknown[2], ranges[12]; } info;
        if (!CALL_STD(GAME_VAR(uint32_t, 0x5da160), codepage, &info)) return 0;
        if (a_length > 0) return info.max_size >= 2 && is_first_half_5cf81b(info.ranges, a) ? 2 : 3;
        if (b_length > 0) return info.max_size >= 2 && is_first_half_5cf81b(info.ranges, b) ? 2 : 1;
    }

    uint32_t to_wide = 0x5da1f4;
    int a_wide = CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 9, a, a_length, 0, 0);
    if (!a_wide) return 0;
    uint16_t *wide_a = __builtin_alloca((a_wide * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 1, a, a_length, wide_a, a_wide)) return 0;
    int b_wide = CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 9, b, b_length, 0, 0);
    if (!b_wide) return 0;
    uint16_t *wide_b = __builtin_alloca((b_wide * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 1, b, b_length, wide_b, b_wide)) return 0;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da09c), locale, flags, wide_a, a_wide, wide_b, b_wide);
}
