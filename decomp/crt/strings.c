/* C string functions */
#include "../decomp.h"

/* Multibyte-aware bounded string copy with CRT locking and zero padding. */
GAME_FN(0x5c31a0, CDECLCALL, uint32_t, Multibyte_CopyN, (uint8_t *dest, const uint8_t *src, uint32_t count)) {
    if (Codepage_IsMultibyte == 0) {
        return CALL(Crt_StrNCopy, dest, src, count);
    }

    CALL(Crt_Lock, 0x19);

    uint32_t left = count;
    uint8_t *out = dest;
    const uint8_t *in = src;

    while (left != 0) {
        uint8_t b = *in;
        left--;
        uint8_t lead = Codepage_LeadByteFlags[b];
        *out = b;

        if ((lead & 4) == 0) {
            out++;
            in++;
            if (b == 0) {
                break;
            }
        } else {
            out++;
            in++;
            if (left == 0) {
                out[-1] = 0;
                break;
            }

            uint8_t b2 = *in;
            left--;
            *out = b2;
            out++;
            in++;
            if (b2 == 0) {
                out[-2] = 0;
                break;
            }
        }
    }

    if (left != 0) {
        for (uint32_t i = 0; i < left; i++) {
            out[i] = 0;
        }
    }

    CALL(Crt_Unlock, 0x19);
    return (uint32_t)dest;
}

/* returns the length of a null-terminated 16-bit string */
GAME_FN(0x5c360e, CDECLCALL, uint32_t, WideStr_Len, (const uint16_t *str)) {
    const uint16_t *end = str;
    while (*end) {
        end++;
    }
    return (uint32_t)(end - str);
}

/* locale-aware string comparison using the multibyte lead-byte table at Codepage_LeadByteFlags */
GAME_FN(0x5c362b, CDECLCALL, int32_t, Multibyte_CompareLocale, (const uint8_t *p1, const uint8_t *p2)) {
    if (Codepage_IsMultibyte == 0) {
        return (int32_t)CALL(Crt_StrCmp, p1, p2);
    }

    CALL(Crt_Lock, 0x19);

    for (;;) {
        uint8_t first1 = *p1++;
        uint16_t a = first1;
        if (Codepage_LeadByteFlags[first1] & 4) {
            uint8_t second1 = *p1;
            if (second1 == 0) {
                a = 0;
            } else {
                a = (uint16_t)((first1 << 8) | second1);
                p1++;
            }
        }

        uint8_t first2 = *p2++;
        uint16_t b = first2;
        if (Codepage_LeadByteFlags[first2] & 4) {
            uint8_t second2 = *p2;
            if (second2 == 0) {
                b = 0;
            } else {
                b = (uint16_t)((first2 << 8) | second2);
                p2++;
            }
        }

        if (a != b) {
            CALL(Crt_Unlock, 0x19);
            return (b < a) ? 1 : -1;
        }
        if (a == 0) {
            CALL(Crt_Unlock, 0x19);
            return 0;
        }
    }
}

/* copies a null-terminated UTF-16 string from src to dst */
GAME_FN(0x5c36da, CDECLCALL, void, WideStr_Copy, (uint16_t *dst, const uint16_t *src)) {
    uint16_t c = *src;
    *dst = c;
    for (;;) {
        dst++;
        src++;
        if (c == 0) break;
        c = *src;
        *dst = c;
    }
}

/* the C library's strncpy */
GAME_FN(0x5c3700, CDECLCALL, char *, Crt_StrNCopy, (char *dst, const char *src, uint32_t size)) {
    uint32_t i = 0;
    for (; i < size && src[i]; i++) dst[i] = src[i];
    for (; i < size; i++) dst[i] = 0;
    return dst;
}

/* scans a byte range with the character-class table; skips trail bytes of lead bytes, -1 if a lead byte ends exactly at the end pointer */
GAME_FN(0x5c5dbb, CDECLCALL, uint32_t, Mbs_ValidateRange, (uint8_t *start, uint8_t *end)) {
    if (Codepage_IsMultibyte != 0) {
        uint8_t *p = start;
        CALL(Crt_Lock, 0x19);
        while (p <= end) {
            uint8_t c = *p;
            if (c == 0)
                break;
            if (!(Codepage_LeadByteFlags[c] & 4)) {
                p++;
                continue;
            }
            p++;
            if (p == end) {
                CALL(Crt_Unlock, 0x19);
                return 0xffffffffu;
            }
            if (*p == 0) {
                CALL(Crt_Unlock, 0x19);
                return 0;
            }
            p++;
        }
        CALL(Crt_Unlock, 0x19);
    }
    return 0;
}

/* the C library's strncmp */
GAME_FN(0x5c5e20, CDECLCALL, int, Crt_StrNCompare, (const uint8_t *a, const uint8_t *b, uint32_t size)) {
    for (; size; size--, a++, b++) {
        if (*a != *b) return *a < *b ? -1 : 1;
        if (!*a) break;
    }
    return 0;
}

/* the C library's strlen */
GAME_FN(0x5c6070, CDECLCALL, uint32_t, Crt_StrLen, (const char *text)) {
    const char *p = text;
    while (*p) p++;
    return p - text;
}

/* the C library's strcmp */
GAME_FN(0x5c6f80, CDECLCALL, int, Crt_StrCmp, (const uint8_t *a, const uint8_t *b)) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b ? 0 : *a < *b ? -1 : 1;
}

/* copies text (including its terminator) to text + offset using memmove */
GAME_FN(0x5c77fe, CDECLCALL, void, Str_CopyToOffset, (char *text, uint32_t offset)) {
    if (offset != 0) {
        uint32_t len = CALL(Crt_StrLen, text);
        CALL(Mem_MoveBytes, text + offset, text, len + 1);
    }
}

/* strcspn: length of the initial part of str that contains no character from reject */
GAME_FN(0x5c9130, CDECLCALL, int32_t, Crt_StrSpanNotIn, (const uint8_t *str, const uint8_t *reject)) {
    uint8_t seen[32];
    int32_t count;
    uint32_t c;
    int i;
    for (i = 0; i < 32; i++) seen[i] = 0;
    for (;;) {
        c = *reject;
        if (c == 0) break;
        reject++;
        seen[c >> 3] |= (uint8_t)(1u << (c & 7));
    }
    count = -1;
    for (;;) {
        count++;
        c = *str;
        if (c == 0) return count;
        str++;
        if ((seen[c >> 3] >> (c & 7)) & 1) return count;
    }
}

/* strchr: first character of str that appears in set, or NULL if none */
GAME_FN(0x5c9170, CDECLCALL, uint8_t *, Crt_StrFindAny, (uint8_t *str, uint8_t *set)) {
    uint32_t bitmap[8] = {0};
    uint32_t c;

    for (;;) {
        c = *set;
        if (c == 0) break;
        set++;
        bitmap[c >> 5] |= 1u << (c & 31);
    }

    for (;;) {
        c = *str;
        if (c == 0) return 0;
        str++;
        if ((bitmap[c >> 5] >> (c & 31)) & 1u) return str - 1;
    }
}

/* strcpy: copies a NUL-terminated string, byte-by-byte until src is 4-aligned then word-at-a-time */
GAME_FN(0x5c91b0, CDECLCALL, void *, Crt_StrCopy, (uint8_t *dst, const uint8_t *src)) {
    uint8_t *out = dst;

    while (((uint32_t)src & 3) != 0) {
        uint8_t b = *src++;
        if (b == 0) {
            *out = 0;
            return dst;
        }
        *out++ = b;
    }

    for (;;) {
        uint32_t w = *(const uint32_t *)src;
        src += 4;
        if (((w ^ 0xffffffffu ^ (w + 0x7efefeffu)) & 0x81010100u) != 0) {
            if ((uint8_t)w == 0) {
                *out = 0;
                return dst;
            }
            if ((uint8_t)(w >> 8) == 0) {
                *(uint16_t *)out = (uint16_t)w;
                return dst;
            }
            if ((w & 0xff0000u) == 0) {
                *(uint16_t *)out = (uint16_t)w;
                out[2] = 0;
                return dst;
            }
            if ((w & 0xff000000u) == 0) {
                *(uint32_t *)out = w;
                return dst;
            }
        }
        *(uint32_t *)out = w;
        out += 4;
    }
}

/* strcat: appends src to dest, returns dest */
GAME_FN(0x5c91c0, CDECLCALL, uint32_t, Crt_StrAppend, (uint8_t *dest, uint8_t *src)) {
    uint8_t *scan = dest;
    uint8_t *out;
    uint32_t word, check;
    int found = 0;

    if (((uint32_t)scan & 3) != 0) {
        do {
            uint8_t c = *scan;
            scan++;
            if (c == 0) {
                out = scan - 1;
                found = 1;
                break;
            }
        } while (((uint32_t)scan & 3) != 0);
    }
    if (!found) {
        for (;;) {
            word = *(uint32_t *)scan;
            check = 0x7efefeffu + word;
            check = (word ^ 0xffffffffu) ^ check;
            scan += 4;
            if ((check & 0x81010100u) == 0)
                continue;
            word = *(uint32_t *)(scan - 4);
            if ((word & 0xff) == 0) { out = scan - 4; break; }
            if ((word & 0xff00) == 0) { out = scan - 3; break; }
            if ((word & 0xff0000) == 0) { out = scan - 2; break; }
            if ((word & 0xff000000u) == 0) { out = scan - 1; break; }
        }
    }

    if (((uint32_t)src & 3) != 0) {
        for (;;) {
            uint8_t c = *src;
            src++;
            if (c == 0) {
                *out = c;
                return (uint32_t)dest;
            }
            *out = c;
            out++;
            if (((uint32_t)src & 3) == 0)
                break;
        }
    }

    for (;;) {
        uint32_t next = *(uint32_t *)src;
        uint32_t again;
        check = 0x7efefeffu + next;
        check = (next ^ 0xffffffffu) ^ check;
        again = *(uint32_t *)src;
        src += 4;
        if ((check & 0x81010100u) != 0) {
            if ((next & 0xff) == 0) {
                *out = (uint8_t)next;
                return (uint32_t)dest;
            }
            if ((next & 0xff00) == 0) {
                *(uint16_t *)out = (uint16_t)next;
                return (uint32_t)dest;
            }
            if ((next & 0xff0000) == 0) {
                *(uint16_t *)out = (uint16_t)next;
                out[2] = 0;
                return (uint32_t)dest;
            }
            if ((next & 0xff000000u) == 0) {
                *(uint32_t *)out = next;
                return (uint32_t)dest;
            }
        }
        *(uint32_t *)out = next;
        out += 4;
    }
}

/* parses a hex string (digits, a-f, A-F) into an integer; non-hex chars are treated with the same -48 offset as digits */
GAME_FN(0x5c9aed, CDECLCALL, int32_t, String_HexToInt, (const char *s)) {
    uint32_t acc = 0;
    for (;;) {
        int8_t c = (int8_t)*s++;
        if (c == 0)
            return (int32_t)acc;
        if (c >= 0x61 && c <= 0x66)
            c = (int8_t)(c + (int8_t)0xd9);
        else if (c >= 0x41 && c <= 0x46)
            c = (int8_t)(c + (int8_t)0xf9);
        acc = ((acc + 0xffffffdu) << 4) + (uint32_t)(int32_t)c;
    }
}

/* _stricmp: case-insensitive string compare, locale-aware path takes the CRT lock */
GAME_FN(0x5cdb20, CDECLCALL, int32_t, Crt_StrCompareNoCase, (const uint8_t *s1, const uint8_t *s2)) {
    uint8_t c1, c2 = 0xff;
    uint32_t locked;
    int32_t res;

    if (Locale_CtypeId == 0) {
        for (;;) {
            for (;;) {
                if (c2 == 0) {
                    return 0;
                }
                c2 = *s2++;
                c1 = *s1++;
                if (c1 == c2) {
                    continue;
                }
                break;
            }
            {
                uint8_t t = (uint8_t)(c2 - 0x41);
                t = (uint8_t)(t + ((t < 0x1a) ? 0x20 : 0));
                uint8_t low2 = (uint8_t)(t + 0x41);
                t = (uint8_t)(c1 - 0x41);
                t = (uint8_t)(t + ((t < 0x1a) ? 0x20 : 0));
                uint8_t low1 = (uint8_t)(t + 0x41);
                if (low1 == low2) {
                    continue;
                }
                return (low1 < low2) ? -1 : 1;
            }
        }
    }

    Locale_ReaderCount += 1;
    if (GAME_VAR(int32_t, ADDR(Locale_SetterActive)) > 0) {
        Locale_ReaderCount -= 1;
        CALL(Crt_Lock, 0x13);
        locked = 1;
    } else {
        locked = 0;
    }

    /* both keep the upper bytes tolower gave back, like the original's registers */
    uint32_t w1 = 0, w2 = 0xff;
    while ((uint8_t)w2 != 0) {
        w2 = (w2 & ~0xffu) | *s2++;
        w1 = (w1 & ~0xffu) | *s1++;
        if ((uint8_t)w1 == (uint8_t)w2) continue;
        w1 = CALL(Crt_ToLowerLocale, w1);
        w2 = CALL(Crt_ToLowerLocale, w2);
        if ((uint8_t)w1 == (uint8_t)w2) continue;
        w2 = (uint8_t)w1 < (uint8_t)w2 ? 0xffffffffu : 1;
        break;
    }
    res = (int32_t)w2;

    if (locked == 0) {
        Locale_ReaderCount -= 1;
    } else {
        CALL(Crt_Unlock, 0x13);
    }
    return res;
}

/* the C library's strnicmp */
GAME_FN(0x5cdbf0, CDECLCALL, int, Crt_StrNCompareNoCase, (const uint8_t *a, const uint8_t *b, int count)) {
    if (!count) {
        return 0;
    }
    uint32_t x, y;
    if (!Locale_CtypeId) {   /* no language set: only A to Z have two forms */
        do {
            x = *a;
            y = *b;
            if (!x || !y) {
                break;
            }
            a++;
            b++;
            if (x >= 'A' && x <= 'Z') {
                x += 0x20;
            }
            if (y >= 'A' && y <= 'Z') {
                y += 0x20;
            }
        } while (x == y && --count);
        return x == y ? 0 : x < y ? -1 : 1;
    }

    int locked = 0;
    Locale_ReaderCount++;
    if ((int32_t)Locale_SetterActive > 0) {
        Locale_ReaderCount--;
        CALL(Crt_Lock, 0x13);
        locked = 1;
    }
    do {
        x = *a;
        y = *b;
        if (!x || !y) {
            break;
        }
        a++;
        b++;
        y = CALL(Crt_ToLowerLocale, y);
        x = CALL(Crt_ToLowerLocale, x);
    } while (x == y && --count);
    if (locked) {
        CALL(Crt_Unlock, 0x13);
    } else {
        Locale_ReaderCount--;
    }
    return x == y ? 0 : x < y ? -1 : 1;
}

/* the C library: compares by the language's order, ignoring case */
GAME_FN(0x5cf3ad, CDECLCALL, int, String_CompareMbNoCase, (const char *a, const char *b, uint32_t size)) {
    if (!size) return 0;
    int order = CALL(String_CompareA, Codepage_Lcid, 1, a, size, b, size, Codepage_Current);
    return order ? order - 2 : 0x7fffffff;
}

/* strnlen: the length of the string, capped at n. When the cap runs out the byte at s[n]
 * is still looked at, so the read stays even though it cannot change the answer */
GAME_FN(0x5cfa98, CDECLCALL, int32_t, Crt_StrNLen, (const char *s, int32_t n)) {
    const char *p = s;
    int32_t left = n;
    while (left != 0 && *p != '\0') {
        p++;
        left--;
    }
    if (*p != '\0') return n;
    return (int32_t)(p - s);
}

/* multibyte-aware strchr: searches string for a character or a two-byte multibyte character */
GAME_FN(0x5cfd6a, CDECLCALL, uint32_t, String_FindCharMb, (uint8_t *str, uint32_t ch)) {
    if (Codepage_IsMultibyte == 0) {
        return CALL(Crt_StrFindChar, str, ch);
    }

    CALL(Crt_Lock, 0x19);
    uint8_t *p = str;

    for (;;) {
        uint32_t c = *p;
        if (c == 0) break;
        if ((Codepage_LeadByteFlags[c] & 4) == 0) {
            if (ch == c) break;
            p++;
        } else {
            uint8_t next = p[1];
            p++;
            if (next == 0) {
                CALL(Crt_Unlock, 0x19);
                return 0;
            }
            if (ch == ((c << 8) | next)) {
                CALL(Crt_Unlock, 0x19);
                return (uint32_t)(p - 1);
            }
            p++;
        }
    }

    CALL(Crt_Unlock, 0x19);
    return (ch == *p) ? (uint32_t)p : 0;
}

/* duplicates a NUL-terminated string into newly allocated memory, returning NULL on failure */
GAME_FN(0x5cfe01, CDECLCALL, uint32_t, Crt_StrDuplicate, (const char *src)) {
    if (src == NULL) return 0;

    uint32_t len = CALL(Crt_StrLen, src);
    uint32_t copy = CALL(Crt_Malloc, len + 1);
    if (copy == 0) return 0;

    return CALL(Crt_StrCopy, copy, src);
}

/* the C library's strchr */
GAME_FN(0x5cfe40, CDECLCALL, const char *, Crt_StrFindChar, (const char *text, char c)) {
    for (;; text++) {
        if (*text == c) return text;
        if (*text == 0) return 0;
    }
}
