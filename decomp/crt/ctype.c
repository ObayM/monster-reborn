/* Character classes, atoi, sprintf, wide conversion */
#include "../decomp.h"

/* CRT tolower with the locale lock: ASCII fast path when no locale is set, otherwise the locked locale-aware path */
GAME_FN(0x5c4193, CDECLCALL, int32_t, Crt_ToLower, (int32_t c)) {
    uint32_t locked = 0;
    if (Locale_CtypeId == 0) {
        if (c >= 0x41 && c <= 0x5a) {
            return c + 0x20;
        }
        return c;
    }
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(Crt_ToLowerLocale, c);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    }
    return c;
}

/* CRT tolower for one char or DBCS char, locale-aware */
GAME_FN(0x5c4202, CDECLCALL, int32_t, Crt_ToLowerLocale, (int32_t c)) {
    uint8_t text[4];
    uint8_t lowered[4];
    uint32_t type;
    int32_t length;

    *(int32_t *)text = c;
    *(int32_t *)lowered = 0;

    if (Locale_CtypeId == 0) {
        if (c >= 'A' && c <= 'Z') {
            c += 0x20;
        }
        return c;
    }

    if (c < 0x100) {
        if (Locale_MaxCharBytes > 1) {
            type = CALL(Char_GetTypeMask, c, 1);
        } else {
            type = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & 1;
        }
        if (type == 0) {
            return c;
        }
    }

    if (GAME_VAR(uint8_t *, ADDR(Ctype_Table))[((uint32_t)(c >> 8) & 0xff) * 2 + 1] & 0x80) {
        text[2] = 0;
        text[0] = (uint8_t)(c >> 8);
        text[1] = (uint8_t)c;
        length = 2;
    } else {
        text[1] = 0;
        text[0] = (uint8_t)c;
        length = 1;
    }

    type = CALL(Crt_MapLocaleString, Locale_CtypeId, 0x100, text, length, lowered, 3, 0, 1);
    if (type == 0) {
        return c;
    }
    if (type == 1) {
        return (int32_t)lowered[0];
    }
    return (int32_t)(((uint32_t)lowered[1] << 8) | lowered[0]);
}

/* true when the character is a lowercase letter */
GAME_FN(0x5c42cd, CDECLCALL, uint32_t, Ctype_IsLower, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 2);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 2;
}

/* tests bit 8 of the character's type entry */
GAME_FN(0x5c42f5, CDECLCALL, uint32_t, Flags_HasBit8, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 8);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 8;
}

/* true when the character is a control character */
GAME_FN(0x5c431d, CDECLCALL, uint32_t, Ctype_IsControl, (uint32_t ch)) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, 0x20);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 0x20;
}

/* one character type test: the fast table normally, the resolver for wide characters */
static uint32_t ctype_flag(uint32_t ch, uint32_t mask) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, mask);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & mask;
}

/* atoi: skip whitespace, take an optional sign, then the decimal digits */
GAME_FN(0x5c4345, CDECLCALL, int32_t, Atoi_Parse, (const uint8_t *text)) {
    while (ctype_flag(*text, 8)) {
        text++;
    }
    uint32_t c = *text++;
    uint32_t negative = (c == '-');
    if (c == '-' || c == '+') {
        c = *text++;
    }
    int32_t value = 0;
    while (ctype_flag(c, 4)) {
        value = value * 10 + c - '0';
        c = *text++;
    }
    if (negative) {
        value = -value;
    }
    return value;
}

/* atoi's entry point, forwarding to the parser */
GAME_FN(0x5c43d0, CDECLCALL, uint32_t, Atoi_Wrapper, (const uint8_t *text)) {
    return (uint32_t)CALL(Atoi_Parse, text);
}

typedef struct {
    char *ptr;      /* 0x00 */
    int32_t cnt;    /* 0x04 */
    char *base;     /* 0x08 */
    int32_t flag;   /* 0x0c */
    int32_t pad[4];
} FakeFile;

/* sprintf: format into a stack FILE, then terminate the buffer */
GAME_FN(0x5c43db, CDECLCALL, int32_t, Sprintf_Format, (char *buf, const char *fmt, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    FakeFile f;
    f.base = buf;
    f.ptr = buf;
    f.flag = 0x42;
    f.cnt = 0x7fffffff;
    int32_t written = (int32_t)CALL(Output_PrintfCore, &f, fmt, (uint32_t *)STACK_ARGS(uint32_t, 2));
    f.cnt--;
    if (f.cnt < 0) {
        CALL(CRT_Fputc, 0, &f);
    } else {
        *f.ptr = 0;
    }
    return written;
}

/* wcstombs, taking the locale lock when a locale change is in progress */
GAME_FN(0x5c442d, CDECLCALL, uint32_t, String_WcstombsThreadSafe, (char *dest, const uint16_t *src, uint32_t count)) {
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    int locked = 0;
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    uint32_t result = CALL(String_Wcstombs, dest, src, count);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    }
    return result;
}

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

/* wide-string length-with-terminator within a max count; returns count if no NUL found */
GAME_FN(0x5c4639, CDECLCALL, int32_t, String_WideLengthBounded, (uint16_t *str, int32_t count)) {
    uint16_t *p = str;
    int32_t left = count;

    if (left != 0) {
        do {
            if (*p == 0) return (int32_t)(((int32_t)((uint8_t *)p - (uint8_t *)str)) >> 1) + 1;
            p++;
            left--;
        } while (left != 0);
    }
    return count;
}

/* CRT toupper: ASCII fast path when no locale is set, otherwise locked call to the locale-aware version */
GAME_FN(0x5c517f, CDECLCALL, int32_t, Crt_ToUpper, (int32_t c)) {
    int32_t locked = 0;

    if (GAME_VAR(int32_t, ADDR(Locale_CtypeId)) == 0) {
        if (c >= 0x61 && c <= 0x7a) return c - 0x20;
        return c;
    }
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    if (GAME_VAR(int32_t, ADDR(Locale_SetterActive)) != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(Crt_ToUpperLocale, c);
    if (locked) CALL(Crt_Unlock, 0x13);
    else WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    return c;
}

/* CRT toupper-style: locale-aware uppercase conversion of a char (handles double-byte chars) */
GAME_FN(0x5c51ee, CDECLCALL, uint32_t, Crt_ToUpperLocale, (uint32_t c)) {
    int32_t ch = (int32_t)c;
    uint32_t in = c;
    uint32_t out;
    uint32_t r;

    if (GAME_VAR(int32_t, ADDR(Locale_CtypeId)) == 0) {
        if (ch >= 0x61 && ch <= 0x7a) return (uint32_t)(ch - 0x20);
        return c;
    }

    /* an ASCII or single-byte char is looked up in the ctype table directly */
    if (ch < 0x100) {
        if (Locale_MaxCharBytes > 1) r = CALL(Char_GetTypeMask, ch, 2);
        else r = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & 2;
        if (r == 0) return (uint32_t)ch;
    }

    uint8_t *ap = (uint8_t *)&in;
    uint8_t *ctype = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
    uint8_t lead = (uint8_t)(ch >> 8);
    int len;
    if (ctype[(uint32_t)lead * 2 + 1] & 0x80) {
        ap[2] = 0;
        ap[0] = lead;
        ap[1] = (uint8_t)ch;
        len = 2;
    } else {
        ap[1] = 0;
        ap[0] = (uint8_t)ch;
        len = 1;
    }

    r = CALL(Crt_MapLocaleString, Locale_CtypeId, 0x200, &in, len, &out, 3, 0, 1);
    if (r == 0) return (uint32_t)ch;
    if (r == 1) return out & 0xff;
    return ((out >> 8) & 0xff) << 8 | (out & 0xff);
}

/* Counts itself as a user of the locale, and while a locale setter is active takes the CRT lock around CRT_WctombImpl */
GAME_FN(0x5cd754, CDECLCALL, uint32_t, CRT_WctombLocked, (uint32_t out, uint32_t ch)) {
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));
    uint32_t locked = (Locale_SetterActive != 0);
    if (locked) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
    }

    uint32_t result = CALL(CRT_WctombImpl, out, ch);

    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
    return result;
}

/* the C library's wctomb */
GAME_FN(0x5cd7ad, CDECLCALL, int, CRT_WctombImpl, (char *out, uint16_t ch)) {
    if (!out) return 0;
    if (!Locale_CtypeId) {
        if (ch <= 0xff) {
            *out = (char)ch;
            return 1;
        }
    } else {
        uint32_t used_default = 0;
        int size = WIN32(WideCharToMultiByte, Locale_CodePage, 0x220, &ch, 1,
                            out, GAME_VAR(uint32_t, ADDR(Locale_MaxCharBytes)), 0, &used_default);
        if (size && !used_default) return size;
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 42;   /* EILSEQ */
    return -1;
}

/* increments a global reference count, optionally locks around a call, then decrements/unlocks */
GAME_FN(0x5ce432, CDECLCALL, uint32_t, Char_ConvertToWideSafe, (uint16_t *out, const uint8_t *in, uint32_t inLen)) {
    WIN32(InterlockedIncrement, ADDR(Locale_ReaderCount));

    int locked = 0;
    if (Locale_SetterActive != 0) {
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }

    uint32_t result = CALL(Char_ConvertFirstToWide, out, in, inLen);

    if (locked)
        CALL(Crt_Unlock, 0x13);
    else
        WIN32(InterlockedDecrement, ADDR(Locale_ReaderCount));

    return result;
}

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

/* the "flag 4" test of the codepage tables */
GAME_FN(0x5ce5ed, CDECLCALL, uint32_t, Char_TestFlag4, (uint32_t ch)) {
    return CALL(Char_TestTables, ch, 0, 4);
}

/* checks flag tables for a character index: byte flag mask or word flag mask */
GAME_FN(0x5ce5fe, CDECLCALL, uint32_t, Char_TestTables, (uint32_t ch, uint32_t wordMask, uint32_t byteMask)) {
    uint32_t index = ch & 0xff;
    if ((Codepage_LeadByteFlags[index] & (uint8_t)byteMask) != 0) return 1;
    if (wordMask != 0 && (GAME_VAR(uint16_t, ADDR(Ctype_DefaultWideTable) + index * 2) & wordMask) != 0) return 1;
    return 0;
}
