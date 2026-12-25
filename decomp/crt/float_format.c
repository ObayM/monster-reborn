/* %e %f %g formatting */
#include "../decomp.h"

/* scans a string for a char then inserts a global char at that spot and shifts the tail right by one */
GAME_FN(0x5c73fd, CDECLCALL, void, Crt_InsertDecimalPoint, (uint8_t *text)) {
    uint8_t *p = text;
    if (CALL(Crt_ToLower, (int32_t)(int8_t)*p) != 'e') {
        uint32_t flags;
        do {
            p++;
            if (Locale_MaxCharBytes > 1) flags = CALL(Char_GetTypeMask, (int32_t)(int8_t)*p, 4);
            else flags = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(int32_t)(int8_t)*p * 2] & 4;
        } while (flags != 0);
    }
    uint8_t prev = *p;
    *p++ = Locale_DecimalPoint;
    do {
        uint8_t c = *p;
        *p++ = prev;
        prev = c;
    } while (p[-1] != 0);
}

/* the runtime's: drops zeros at the end of a number's decimals */
GAME_FN(0x5c7457, CDECLCALL, void, Crt_CropZeros, (char *text))
{
    char point = GAME_VAR(char, ADDR(Locale_DecimalPoint));
    while (*text && *text != point) text++;
    if (!*text) return;
    text++;
    while (*text && *text != 'e' && *text != 'E') text++;
    char *end = text;
    do text--; while (*text == '0');
    if (*text == point) text--;
    do *++text = *end; while (*end++);
}

/* the C runtime's _positive */
GAME_FN(0x5c74a5, CDECLCALL, uint32_t, Crt_IsPositive, (const double *value)) { return *value >= Crt_PositiveZero; }

/* scanf's text to float or double */
GAME_FN(0x5c74bd, CDECLCALL, void, Crt_FloatAssign, (int is_double, uint32_t *to, const char *text)) {
    uint32_t bits[2];
    if (is_double) {
        CALL(ExtFloat_ValueToDouble, bits, text);
        to[0] = bits[0];
        to[1] = bits[1];
    } else {
        CALL(ExtFloat_ValueToFloat, bits, text);
        to[0] = bits[0];
    }
}

/* the C runtime's _cftoe: printf's %e */
GAME_FN(0x5c74fb, CDECLCALL, char *, Crt_Cftoe, (uint32_t *value, char *out, int digits, uint32_t caps)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(Float_ToDigitsRecord, value[0], value[1], &num, text);
    CALL(Float_RoundDigits, out + (num.sign == '-') + (digits > 0), digits + 1, &num);
    CALL(Float_FormatExponent, out, digits, caps, &num, 0);
    return out;
}

typedef struct FloatStrInfo FloatStrInfo;

struct FloatStrInfo {
    int32_t sign;      /* 0x00 */
    int32_t exp;       /* 0x04 */
    int32_t unk08;     /* 0x08 */
    uint8_t *digits;   /* 0x0c */
};
_Static_assert(offsetof(FloatStrInfo, sign) == 0x00 &&
               offsetof(FloatStrInfo, exp) == 0x04 &&
               offsetof(FloatStrInfo, digits) == 0x0c, "FloatStrInfo");

/* writes the "e+NNN" exponent suffix of a floating-point string after the mantissa digits */
GAME_FN(0x5c755c, CDECLCALL, uint8_t *, Float_FormatExponent,
        (uint8_t *buf, int32_t count, int32_t upper, FloatStrInfo *info, uint8_t compact))
{
    if (compact) {
        uint8_t *start = buf;
        if (info->sign == '-')
            start = buf + 1;
        CALL(Str_CopyToOffset, start, count > 0 ? 1 : 0);
    }

    uint8_t *pos = buf;
    if (info->sign == '-') {
        buf[0] = '-';
        pos = buf + 1;
    }

    if (count > 0) {
        pos[0] = pos[1];
        pos++;
        pos[0] = Locale_DecimalPoint;
    }

    uint8_t *tail = pos + count + (compact ? 0 : 1);
    uint8_t *exponent = (uint8_t *)CALL(Crt_StrCopy, tail, STR(0x5dde68, "e+000"));
    if (upper)
        exponent[0] = 'E';

    uint8_t *digit = exponent + 1;
    if (info->digits[0] != '0') {
        int32_t exp = info->exp - 1;
        if (exp < 0) {
            exp = -exp;
            digit[0] = '-';
        }
        digit++;
        if (exp >= 100) {
            digit[0] += exp / 100;
            exp %= 100;
        }
        digit++;
        if (exp >= 10) {
            digit[0] += exp / 10;
            exp %= 10;
        }
        digit[1] += exp;
    }
    return buf;
}

/* the C runtime's _cftof: printf's %f */
GAME_FN(0x5c761e, CDECLCALL, char *, Crt_FormatFloatFixed, (uint32_t *value, char *out, int digits)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(Float_ToDigitsRecord, value[0], value[1], &num, text);
    CALL(Float_RoundDigits, out + (num.sign == '-'), num.point + digits, &num);
    CALL(Float_FormatFixedBody, out, digits, &num, 0);
    return out;
}

/* formats a number body into a buffer, placing decimal separator and zero-fill padding */
GAME_FN(0x5c7673, CDECLCALL, char *, Float_FormatFixedBody,
        (char *out, int32_t frac, int32_t *spec, uint32_t flag))
{
    uint32_t lsb = (uint32_t)spec[1] - 1;

    if ((uint8_t)flag != 0 && lsb == (uint32_t)frac) {
        uint8_t *last = (uint8_t *)out + lsb + (spec[0] == '-' ? 1 : 0);
        last[0] = '0';
        last[1] = '\0';
    }

    uint8_t *pos = (uint8_t *)out;
    if (spec[0] == '-') {
        pos[0] = '-';
        pos++;
    }

    int32_t point = spec[1];
    if (point > 0) {
        pos += point;
    } else {
        CALL(Str_CopyToOffset, pos, 1);
        pos[0] = '0';
        pos++;
    }

    if (frac > 0) {
        CALL(Str_CopyToOffset, pos, 1);
        pos[0] = Locale_DecimalPoint;
        point = spec[1];
        pos++;
        if (point < 0) {
            int32_t fill = -point;
            if ((uint8_t)flag != 0 || frac >= fill)
                frac = fill;
            CALL(Str_CopyToOffset, pos, (uint32_t)frac);
            CALL(Crt_MemSet, pos, '0', (uint32_t)frac);
        }
    }

    return out;
}

/* the C runtime's _cftog: printf's %g, as %e or %f depending on the exponent */
GAME_FN(0x5c771a, CDECLCALL, uint32_t, Crt_FormatFloatGeneral, (uint32_t *value, char *out, int digits, uint32_t caps)) {
    struct { int sign, point, flag; char *mantissa; } num;
    char text[0x18];
    CALL(Float_ToDigitsRecord, value[0], value[1], &num, text);
    int before = num.point - 1;
    char *p = out + (num.sign == '-');
    CALL(Float_RoundDigits, p, digits, &num);
    int exponent = num.point - 1;
    if (exponent < -4 || exponent >= digits) return CALL(Float_FormatExponent, out, digits, caps, &num, 1);
    if (before < exponent) {   /* rounding made it one digit longer, drop the last one */
        while (*p++) {}
        p[-2] = 0;
    }
    return CALL(Float_FormatFixedBody, out, digits, &num, 1);
}

/* printf's %e, %f and %g */
GAME_FN(0x5c77ad, CDECLCALL, uint32_t, Crt_FormatFloat, (const double *value, char *out, int format, int digits, int capitals)) {
    if (format == 'e' || format == 'E') return CALL(Crt_Cftoe, value, out, digits, capitals);
    if (format == 'f') return CALL(Crt_FormatFloatFixed, value, out, digits);
    return CALL(Crt_FormatFloatGeneral, value, out, digits, capitals);
}
