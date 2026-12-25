#include "../decomp.h"

/* whether the byte falls into one of the first halves in the code page's table of lead byte ranges */
static int is_lead_byte_first_half(const uint8_t *lead_bytes, const uint8_t *text)
{
    for (; lead_bytes[0] && lead_bytes[1]; lead_bytes += 2)
        if (*text >= lead_bytes[0] && *text <= lead_bytes[1]) return 1;
    return 0;
}

/* the C library's CompareStringA: goes through the wide version where the system has one.
 * Answers 1 for less, 2 for equal, 3 for greater, 0 for an error */
GAME_FN(0x5cf81b, CDECLCALL, int, String_CompareA, (uint32_t locale, uint32_t flags, const uint8_t *a, int a_length, const uint8_t *b, int b_length, uint32_t codepage)) {
    int *mode = &GAME_VAR(int, ADDR(String_CompareAMode));
    if (*mode == 0) {
        if (WIN32(CompareStringW, 0, 0, ADDR(Crt_CharTypes), 1, ADDR(Crt_CharTypes), 1)) *mode = 1;
        else if (WIN32(CompareStringA, 0, 0, ADDR(DeckTable_SearchText), 1, ADDR(DeckTable_SearchText), 1)) *mode = 2;
        else return 0;
    }
    if (a_length > 0) a_length = CALL(Crt_StrNLen, a, a_length);
    if (b_length > 0) b_length = CALL(Crt_StrNLen, b, b_length);
    if (*mode == 2) return WIN32(CompareStringA, locale, flags, a, a_length, b, b_length);
    if (*mode != 1) return 0;
    if (codepage == 0) codepage = Locale_CodePage;

    if (a_length == 0 || b_length == 0) {
        if (a_length == b_length) return 2;
        if (b_length > 1) return 1;
        if (a_length > 1) return 3;
        /* one single byte against nothing: half a character counts as nothing */
        struct { uint32_t max_char_size; uint8_t default_char[2], lead_bytes[12]; } cpinfo;
        if (!WIN32(GetCPInfo, codepage, &cpinfo)) return 0;
        if (a_length > 0) return cpinfo.max_char_size >= 2 && is_lead_byte_first_half(cpinfo.lead_bytes, a) ? 2 : 3;
        if (b_length > 0) return cpinfo.max_char_size >= 2 && is_lead_byte_first_half(cpinfo.lead_bytes, b) ? 2 : 1;
    }

    uint32_t to_wide = IMP_MultiByteToWideChar;
    int a_wide = CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 9, a, a_length, 0, 0);
    if (!a_wide) return 0;
    uint16_t *wide_a = __builtin_alloca((a_wide * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 1, a, a_length, wide_a, a_wide)) return 0;
    int b_wide = CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 9, b, b_length, 0, 0);
    if (!b_wide) return 0;
    uint16_t *wide_b = __builtin_alloca((b_wide * 2 + 3) & ~3);
    if (!CALL_STD(GAME_VAR(uint32_t, to_wide), codepage, 1, b, b_length, wide_b, b_wide)) return 0;
    return WIN32(CompareStringW, locale, flags, wide_a, a_wide, wide_b, b_wide);
}
