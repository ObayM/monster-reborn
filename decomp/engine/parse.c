/* Reading words, numbers and colors out of text */
#include "../types/std.h"

GAME_EMPTY_INIT(0x560430, Parse_StaticInit)

/* compares str with the text at *pp case-insensitively; on a full match moves *pp past it */
GAME_FN(0x560460, CDECLCALL, uint8_t, Parse_Match, (char **pp, const char *str)) {
    char *cur;
    if (str == NULL) {
        return 0;
    }
    cur = *pp;
    CALL(Parse_SkipSpace, &cur);
    for (;;) {
        char want = *str;
        char have;
        int32_t a, b;
        if (want == 0) {
            *pp = cur;
            return 1;
        }
        have = *cur;
        cur++;
        str++;
        a = (int32_t)CALL(Crt_ToUpper, (int32_t)want);
        b = (int32_t)CALL(Crt_ToUpper, (int32_t)have);
        if (a != b) {
            return 0;
        }
    }
}

/* steps *text past spaces, tabs and newlines; returns whether the end of the text was reached */
GAME_FN(0x5604d0, CDECLCALL, uint32_t, Parse_SkipSpace, (uint8_t **text))
{
    while (**text == '\n' || **text == '\r' || **text == ' ' || **text == '\t') ++*text;
    return !**text;
}

GAME_FN(0x560500, CDECLCALL, uint32_t, Parse_QuotedInt, (uint8_t **cursor, int32_t *value)) {
    if (CALL(Parse_SkipSpace, cursor))
        return 0xffffffffu;
    if (**cursor != '"')
        return 3;

    (*cursor)++;
    *value = 0;

    int32_t sign = 1;
    uint8_t c = **cursor;
    if (c == '+') {
        (*cursor)++;
    } else if (c == '-') {
        sign = -1;
        (*cursor)++;
    }

    uint32_t read = 1;
    c = **cursor;
    while ((int8_t)c >= '0' && (int8_t)c <= '9') {
        read = 0;
        *value = *value * 10 + ((int8_t)c - '0');
        (*cursor)++;
        c = **cursor;
    }

    *value = *value * sign;

    if (**cursor != '"')
        return 3;
    (*cursor)++;
    return read;
}

/* reads an optionally signed decimal integer into *out; 0 on success, -1 when skipping space hit the end */
GAME_FN(0x5605a0, CDECLCALL, int32_t, Parse_Int, (char **pp, int32_t *out)) {
    if (CALL(Parse_SkipSpace, pp) != 0)
        return -1;

    int32_t sign = 1;
    *out = 0;
    if (**pp == '+' || **pp == '-') {
        if (**pp == '-') sign = -1;
        ++*pp;
    }

    int32_t ok = 1;
    while (**pp >= '0' && **pp <= '9') {
        ok = 0;
        *out = *out * 10 + (**pp - '0');
        ++*pp;
    }

    *out = *out * sign;
    return ok;
}

/* reads a "#rrggbb" color into *out as its red-blue-swapped game value; 0 on success, 3 on a syntax error */
GAME_FN(0x560620, CDECLCALL, int32_t, Parse_QuotedColor, (char **pp, uint32_t *out)) {
    if (CALL(Parse_SkipSpace, pp) != 0)
        return -1;
    if (**pp != '"')
        return 3;
    ++*pp;
    if (**pp != '#')
        return 3;
    ++*pp;

    uint32_t value = 0;
    uint32_t ok = 1;
    for (;;) {
        signed char c = (signed char)**pp;
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
            break;
        ok = 0;
        if (c >= '0' && c <= '9') {
            value = (value << 4) + (c - '0');
        } else {
            value = (value << 4) + ((int32_t)CALL(Crt_ToUpper, (int32_t)c) - '7');
        }
        ++*pp;
    }

    if (**pp != '"')
        return 3;
    ++*pp;

    *out = ((value >> 16) & 0xff) + ((value & 0xff) << 16) + (value & 0xff00);
    return (int32_t)ok;
}

/* reads one whitespace-delimited token from *pp into a new string at out; a flagged lead byte
 * (table bit 4) makes the next byte be taken unconditionally */
GAME_FN(0x560700, CDECLCALL, uint32_t, Token_Read, (uint8_t *out, uint8_t **pp)) {
    String token;
    String *result = (String *)out;
    uint32_t escaped = 0;
    uint32_t needed;
    uint8_t c;

    token.alloc = (uint8_t)(uintptr_t)pp;
    token.text = NULL;
    token.length = 0;
    token.room = 0;

    for (;;) {
        c = **pp;
        if (escaped) {
            if ((uint32_t)(String_NoPosition - token.length) < 2)
                CALL(String_ThrowLengthError);
            needed = token.length + 1;
            if ((uint8_t)CALL(String_Reserve, &token, needed, 0)) {
                token.text[token.length] = c;
                token.length = needed;
                token.text[needed] = 0;
            }
            escaped = 0;
            (*pp)++;
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\0' || c == '\n' || c == '\r')
            break;
        if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4)
            escaped = 1;
        if ((uint32_t)(String_NoPosition - token.length) < 2)
            CALL(String_ThrowLengthError);
        needed = token.length + 1;
        if ((uint8_t)CALL(String_Reserve, &token, needed, 0)) {
            token.text[token.length] = c;
            token.length = needed;
            token.text[needed] = 0;
        }
        (*pp)++;
    }

    result->alloc = token.alloc;
    String_Reset(result);
    CALL(String_AssignSub, result, &token, 0, String_NoPosition);
    Text_Release(token.text);
    return (uint32_t)out;
}
