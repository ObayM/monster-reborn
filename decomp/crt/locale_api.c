/* Locale mapping and character types */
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

/* classifies a character using the fast type table or GetStringTypeA, then masks the result */
GAME_FN(0x5c7b09, CDECLCALL, uint32_t, Char_GetTypeMask, (uint32_t ch, uint32_t mask)) {
    uint32_t table = Ctype_Table;

    /* single byte characters come straight out of the table */
    if (ch + 1U <= 0x100U) return *(uint16_t *)(table + ch * 2U) & mask;

    char bytes[4];
    int length;
    if (*(uint8_t *)(table + ((ch >> 8) & 0xffU) * 2U + 1U) & 0x80U) {   /* lead byte of a double byte character */
        bytes[2] = 0;
        bytes[0] = (char)((ch >> 8) & 0xffU);
        bytes[1] = (char)(ch & 0xffU);
        length = 2;
    } else {
        bytes[1] = 0;
        bytes[0] = (char)(ch & 0xffU);
        length = 1;
    }

    uint16_t type;
    if (!CALL(Crt_GetStringTypeA, 1, (uint32_t)bytes, length, (uint32_t)&type, 0, 0, 1)) return 0;
    return type & mask;
}

/* Reads one locale setting: mode 0 parses up to 4 digits into a byte, mode 1 returns a malloc'd copy of a string */
GAME_FN(0x5cd816, CDECLCALL, int32_t, Locale_ReadSetting, (int32_t mode, uint32_t lcid, uint32_t lctype, uint8_t *out)) {
    char buf[128];
    if (mode == 1) {
        uint32_t on_heap = 0;
        char *src = buf;
        uint32_t length = CALL(Locale_GetInfoA, lcid, lctype, buf, 0x80, 0);
        if (length == 0) {
            uint32_t err = WIN32(GetLastError);
            if (err != 0x7a) return -1;   /* ERROR_INSUFFICIENT_BUFFER: ask for the size first */
            length = CALL(Locale_GetInfoA, lcid, lctype, 0, 0, 0);
            if (length == 0) return -1;
            src = (char *)CALL(Crt_Malloc, length);
            if (src == NULL) return -1;
            on_heap = 1;
            length = CALL(Locale_GetInfoA, lcid, lctype, src, length, 0);
            if (length == 0) {
                CALL(Crt_Free, src);
                return -1;
            }
        }
        {
            uint32_t copy = CALL(Crt_Malloc, length);
            *(uint32_t *)out = copy;
            if (copy != 0) {
                CALL(Crt_StrNCopy, copy, src, length);
                if (on_heap) CALL(Crt_Free, src);
                return 0;
            }
            if (on_heap == 0) return -1;
            CALL(Crt_Free, src);
            return -1;
        }
    }
    if (mode != 0) return -1;

    uint32_t p = ADDR(Locale_SettingBuffer);
    uint32_t read = CALL(Locale_GetInfoW, lcid, lctype, (uint16_t *)p, 4, 0);
    if (read == 0) return -1;
    *out = 0;
    do {
        uint8_t c = *(uint8_t *)p;
        uint32_t type;
        if (Locale_MaxCharBytes > 1) {
            type = CALL(Char_GetTypeMask, c, 4);
        } else {
            type = *(uint8_t *)(uintptr_t)(Ctype_Table + (uint32_t)c * 2) & 4;
        }
        if (type == 0) break;
        *out = (uint8_t)((uint8_t)(*out * 10) + c - 0x30);
        p += 2;
    } while ((int32_t)p < ADDR(Locale_DefaultMonetaryStr));
    return 0;
}

/* the C library's GetStringTypeW: goes through the byte version where the system has no wide one */
GAME_FN(0x5cd94e, CDECLCALL, uint32_t, CRT_GetStringTypeW, (uint32_t info, const uint16_t *text, int length, uint16_t *types, uint32_t codepage, uint32_t locale)) {
    uint32_t *mode = &CRT_StringTypeWMode;
    uint16_t probe[2];
    if (*mode == 0) {
        if (WIN32(GetStringTypeW, 1, ADDR(Crt_CharTypes), 1, probe)) *mode = 1;
        else if (WIN32(GetStringTypeA, 0, 1, ADDR(DeckTable_SearchText), 1, probe)) *mode = 2;
        else return 0;
    }
    if (*mode == 1) return WIN32(GetStringTypeW, info, text, length, types);
    if (*mode != 2) return 0;

    if (codepage == 0) codepage = Locale_CodePage;
    uint32_t size = WIN32(WideCharToMultiByte, codepage, 0x220, text, length, 0, 0, 0, 0);
    if (!size) return 0;
    char *bytes = __builtin_alloca((size + 3) & ~3u);
    CALL(Crt_MemSet, bytes, 0, size);
    if (!WIN32(WideCharToMultiByte, codepage, 0x220, text, length, bytes, size, 0, 0)) return 0;

    /* one type more than there should be: if anything lands there, a character took two bytes */
    uint16_t *found = __builtin_alloca((size * 2 + 5) & ~3u);
    if (locale == 0) locale = Locale_CtypeId;
    found[length] = 0xffff;
    found[length - 1] = 0xffff;
    uint32_t result = WIN32(GetStringTypeA, locale, info, bytes, size, found);
    if (found[length - 1] == 0xffff || found[length] != 0xffff) return 0;
    CALL(Mem_MoveBytes, types, found, length * 2);
    return result;
}

/* CRT helper: GetLocaleInfoW wrapper that falls back to GetLocaleInfoA plus MultiByteToWideChar */
GAME_FN(0x5cf17c, CDECLCALL, int32_t, Locale_GetInfoW, (uint32_t lcid, uint32_t lctype, uint16_t *out, int32_t cch, uint32_t cp)) {
    uint32_t mode = Locale_GetInfoWMode;
    if (mode == 0) {
        if (WIN32(GetLocaleInfoW, 0, 1, 0, 0) != 0) {
            mode = 1;
        } else {
            if (WIN32(GetLocaleInfoA, 0, 1, 0, 0) == 0)
                return 0;
            mode = 2;
        }
        Locale_GetInfoWMode = mode;
    }
    if (mode == 1) {
        return (int32_t)WIN32(GetLocaleInfoW, lcid, lctype, out, cch);
    }
    if (mode != 2)
        return 0;
    if (cp == 0)
        cp = Locale_CodePage;
    uint32_t count = WIN32(GetLocaleInfoA, lcid, lctype, 0, 0);
    if (count == 0)
        return 0;
    char *buf = (char *)__builtin_alloca((count + 3) & ~3u);
    if (buf == NULL)
        return 0;
    if (WIN32(GetLocaleInfoA, lcid, lctype, buf, count) == 0)
        return 0;
    if (cch == 0) {
        return (int32_t)WIN32(MultiByteToWideChar, cp, 1, buf, 0xffffffff, 0, 0);
    }
    return (int32_t)WIN32(MultiByteToWideChar, cp, 1, buf, 0xffffffff, out, cch);
}

/* CRT __crtGetLocaleInfoA: GetLocaleInfoA with a W-API fallback converted via WideCharToMultiByte */
GAME_FN(0x5cf28f, CDECLCALL, int32_t, Locale_GetInfoA, (uint32_t lcid, uint32_t lctype, char *buf, int32_t cch, uint32_t codepage)) {
    int32_t mode = Locale_GetInfoAMode;
    if (mode == 0) {
        if (WIN32(GetLocaleInfoW, 0, 1, 0, 0) != 0) {
            mode = 1;
        } else {
            if (WIN32(GetLocaleInfoA, 0, 1, 0, 0) == 0)
                return 0;
            mode = 2;
        }
        Locale_GetInfoAMode = mode;
    }
    if (mode == 2)
        return (int32_t)WIN32(GetLocaleInfoA, lcid, lctype, buf, cch);
    if (mode != 1)
        return 0;
    if (codepage == 0)
        codepage = Locale_CodePage;
    int32_t count = (int32_t)WIN32(GetLocaleInfoW, lcid, lctype, 0, 0);
    if (count == 0)
        return 0;
    uint16_t *wbuf = (uint16_t *)__builtin_alloca((size_t)((count * 2 + 3) & ~3u));
    if (wbuf == NULL)
        return 0;
    if (WIN32(GetLocaleInfoW, lcid, lctype, wbuf, count) == 0)
        return 0;
    if (cch == 0)
        buf = NULL;
    return (int32_t)WIN32(WideCharToMultiByte, codepage, 0x220, wbuf, -1, buf, cch, 0, 0);
}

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
