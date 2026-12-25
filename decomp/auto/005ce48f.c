#include "../decomp.h"

/* Converts the first multibyte character of a string to UTF-16, with validation */
GAME_FN(0x5ce48f, CDECLCALL, uint32_t, Char_ConvertFirstToWide, (uint16_t *out, const uint8_t *in, uint32_t inLen)) {
    if (in == NULL || inLen == 0) return 0;

    uint8_t first = *in;
    if (first == 0) {
        if (out != NULL) *out = 0;
        return 0;
    }

    if (Locale_CtypeId == 0) {
        if (out != NULL) *out = (uint16_t)first;
        return 1;
    }

    /* bit 0x80 of the table's flag byte marks a lead byte of a multi byte character */
    if ((GAME_VAR(uint8_t, Ctype_Table + first * 2 + 1) & 0x80u) == 0) {
        uint32_t converted = WIN32(MultiByteToWideChar, Locale_CodePage, 9u, in, 1, out, (out != NULL) ? 1u : 0u);
        if (converted != 0) return 1;
        goto fail;
    }

    uint32_t charBytes = Locale_MaxCharBytes;
    if ((int32_t)charBytes > 1) {
        if ((int32_t)inLen < (int32_t)charBytes) goto fail;
        uint32_t converted = WIN32(MultiByteToWideChar, Locale_CodePage, 9u, in, charBytes, out, (out != NULL) ? 1u : 0u);
        charBytes = Locale_MaxCharBytes;
        if (converted != 0) return charBytes;
    }

    if (inLen < charBytes) goto fail;
    if (in[1] != 0) return charBytes;

fail:
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x2a;
    return 0xffffffffu;
}
