#include "../decomp.h"

#define SYSTEM_LOCALE Locale_CtypeId
#define CODE_PAGE Locale_CodePage
#define MAX_CHAR_BYTES Locale_MaxCharBytes

/* the C library's wcstombs */
GAME_FN(0x5c448a, CDECLCALL, uint32_t, String_Wcstombs, (char *dest, const uint16_t *src, uint32_t count)) {
    uint32_t bad = 0;   /* set by WideCharToMultiByte when a character won't convert */
    uint32_t n = 0;

    if (!dest) {
        if (!SYSTEM_LOCALE) return CALL(WideStr_Len, src);
        uint32_t len = WIN32(WideCharToMultiByte, CODE_PAGE, 0x220, src, -1, 0, 0, 0, &bad);
        if (len && !bad) return len - 1;
        goto fail;
    }
    if (!count) return 0;

    if (!SYSTEM_LOCALE) {
        do {
            if (*src > 0xff) goto fail;
            dest[n] = (char)*src;
            if (!*src++) return n;
        } while (++n < count);
        return n;
    }

    if (MAX_CHAR_BYTES == 1) {
        count = (uint32_t)CALL(String_WideLengthBounded, src, count);
        uint32_t len = WIN32(WideCharToMultiByte, CODE_PAGE, 0x220, src, count, dest, count, 0, &bad);
        if (!len || bad) goto fail;
        return dest[len - 1] ? len : len - 1;
    }

    uint32_t len = WIN32(WideCharToMultiByte, CODE_PAGE, 0x220, src, -1, dest, count, 0, &bad);
    if (bad) goto fail;
    if (len) return len - 1;
    if (WIN32(GetLastError) != 0x7a) goto fail;   /* ERROR_INSUFFICIENT_BUFFER */

    /* it doesn't all fit: as many whole characters as there's room for */
    while (n < count) {
        char bytes[2];
        int size = WIN32(WideCharToMultiByte, CODE_PAGE, 0, src, 1, bytes, MAX_CHAR_BYTES, 0, &bad);
        if (!size || bad) goto fail;
        if (size + n > count) break;
        for (int i = 0; i < size; i++, n++) {
            dest[n] = bytes[i];
            if (!bytes[i]) return n;
        }
        src++;
    }
    return n;

fail:
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 42;   /* EILSEQ */
    return -1;
}
