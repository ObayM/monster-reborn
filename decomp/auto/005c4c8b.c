#include "../decomp.h"

/* copies a string, then calls Locale_ConcatStrings(dst, 2, fmt, field) for each non-empty string field at +0x40 and +0x80 */
GAME_FN(0x5c4c8b, CDECLCALL, uint32_t, Locale_CombineNameRecord, (uint32_t a, uint8_t *b)) {
    uint32_t r;
    CALL(Crt_StrCopy, a, b);
    if (b[0x40] != 0) {
        CALL(Locale_ConcatStrings, a, 2, 0x5ddd44, b + 0x40);
    }
    r = (uint32_t)(b + 0x80);
    if (b[0x80] != 0) {
        r = CALL(Locale_ConcatStrings, a, 2, 0x5ebb00, b + 0x80);
    }
    return r;
}
