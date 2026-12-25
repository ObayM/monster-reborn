#include "../decomp.h"

/* formats the mantissa digits and builds the "e+NNN" exponent suffix of a floating-point string */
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

GAME_FN(0x5c755c, CDECLCALL, uint8_t*, FormatFloatStr_5c755c,
        (uint8_t *buf, int32_t count, int32_t upper, FloatStrInfo *info, uint8_t compact))
{
    if (compact != 0) {
        uint8_t *start = buf;
        if (info->sign == 0x2d)
            start = buf + 1;
        (void)CALL(Str_CopyToOffset, start, count > 0 ? 1 : 0);
    }

    uint8_t *p = buf;
    if (info->sign == 0x2d) {
        buf[0] = 0x2d;
        p = buf + 1;
    }

    uint8_t *q = p;
    if (count > 0) {
        uint8_t d = q[1];
        q[0] = d;
        q = q + 1;
        q[0] = GAME_VAR(uint8_t, 0x5f11f8);
    }

    uint32_t extra = (compact == 0) ? 1u : 0u;
    uint8_t *dst = (uint8_t *)((uint32_t)(uintptr_t)q + (uint32_t)count + extra);

    uint8_t *ret = (uint8_t *)(uintptr_t)CALL(strcpy_5c91b0, dst, (const uint8_t *)STR(0x5dde68, "e+000"));

    if (upper != 0)
        ret[0] = 0x45;

    uint8_t *e = ret + 1;
    if (info->digits[0] != 0x30) {
        int32_t exp = (int32_t)((uint32_t)info->exp - 1u);
        if (exp < 0) {
            exp = (int32_t)(0u - (uint32_t)exp);
            e[0] = 0x2d;
        }
        e = e + 1;
        if (exp >= 100) {
            int32_t q100 = exp / 100;
            e[0] = (uint8_t)(e[0] + (uint8_t)q100);
            exp = exp % 100;
        }
        e = e + 1;
        if (exp >= 10) {
            int32_t q10 = exp / 10;
            e[0] = (uint8_t)(e[0] + (uint8_t)q10);
            exp = exp % 10;
        }
        e[1] = (uint8_t)(e[1] + (uint8_t)exp);
    }
    return buf;
}
