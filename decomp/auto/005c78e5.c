#include "../decomp.h"

/* the C library's LCMapStringA: goes through the wide version where the system has one */
GAME_FN(0x5c78e5, CDECLCALL, int, Crt_MapLocaleString, (uint32_t locale, uint32_t flags, const char *text, int length, char *out, int out_length, uint32_t codepage, int strict)) {
    int *mode = &GAME_VAR(int, ADDR(Locale_MapMode));
    if (*mode == 0) {
        if (WIN32(LCMapStringW, 0, 0x100, ADDR(Crt_CharTypes), 1, 0, 0)) *mode = 1;
        else if (WIN32(LCMapStringA, 0, 0x100, ADDR(DeckTable_SearchText), 1, 0, 0)) *mode = 2;
        else return 0;
    }
    if (length > 0) length = CALL(Crt_StrNLen, text, length);
    if (*mode == 2) return WIN32(LCMapStringA, locale, flags, text, length, out, out_length);
    if (*mode != 1) return 0;

    if (codepage == 0) codepage = Locale_CodePage;
    int wide_length = WIN32(MultiByteToWideChar, codepage, strict ? 9 : 1, text, length, 0, 0);
    if (!wide_length) return 0;
    uint16_t *wide = __builtin_alloca((wide_length * 2 + 3) & ~3);
    if (!WIN32(MultiByteToWideChar, codepage, 1, text, length, wide, wide_length)) return 0;
    int mapped_length = WIN32(LCMapStringW, locale, flags, wide, wide_length, 0, 0);
    if (!mapped_length) return 0;

    if (flags & 0x400) {   /* a sort key comes out as bytes, so it is written straight to the caller's buffer */
        if (!out_length) return mapped_length;
        if (mapped_length > out_length) return 0;
        return WIN32(LCMapStringW, locale, flags, wide, wide_length, out, out_length) ? mapped_length : 0;
    }
    uint16_t *mapped = __builtin_alloca((mapped_length * 2 + 3) & ~3);
    if (!WIN32(LCMapStringW, locale, flags, wide, wide_length, mapped, mapped_length)) return 0;
    if (!out_length) out = 0;
    return WIN32(WideCharToMultiByte, codepage, 0x220, mapped, mapped_length, out, out_length, 0, 0);
}
