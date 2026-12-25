#include "../decomp.h"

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
