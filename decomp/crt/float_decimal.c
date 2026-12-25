/* 96-bit math and decimal conversion */
#include "../decomp.h"

/* adds two unsigned 32-bit values with carry detection; *out = sum, returns 1 on overflow */
GAME_FN(0x5ce877, CDECLCALL, uint32_t, UInt96_AddWord, (uint32_t a, uint32_t b, uint32_t *out)) {
    uint32_t sum = a + b;
    *out = sum;
    return sum < a || sum < b;
}

/* the C library: a += b for 96-bit numbers */
GAME_FN(0x5ce898, CDECLCALL, uint32_t, UInt96_Add, (uint32_t *acc, const uint32_t *addend)) {
    if (CALL(UInt96_AddWord, acc[0], addend[0], &acc[0]) && CALL(UInt96_AddWord, acc[1], 1, &acc[1]))
        acc[2]++;
    if (CALL(UInt96_AddWord, acc[1], addend[1], &acc[1]))
        acc[2]++;
    return CALL(UInt96_AddWord, acc[2], addend[2], &acc[2]);
}

/* shifts a 96-bit little-endian integer left by one bit, in place */
GAME_FN(0x5ce8f6, CDECLCALL, void, UInt96_Shl1, (uint32_t *p)) {
    uint32_t lo = p[0];
    uint32_t mid = p[1];

    p[0] = lo << 1;
    p[1] = (mid << 1) | (lo >> 31);
    p[2] = (p[2] << 1) | (mid >> 31);
}

/* shifts a 96-bit little-endian integer right by one bit, in place */
GAME_FN(0x5ce924, CDECLCALL, void, UInt96_Shr1, (uint32_t *p)) {
    uint32_t mid = p[1];
    uint32_t hi = p[2];

    p[1] = (mid >> 1) | (hi << 31);
    p[2] = hi >> 1;
    p[0] = (p[0] >> 1) | (mid << 31);
}

/* Turns a string of digit values into a normalized 96-bit float: the mantissa with the exponent on top. */
GAME_FN(0x5ce951, CDECLCALL, uint32_t, Float12_PackDigits, (char *digits, uint32_t count, uint32_t *out)) {
    uint32_t term[3];
    uint32_t exponent = 0x404e;
    uint32_t result = count;

    out[0] = 0;
    out[1] = 0;
    out[2] = 0;

    for (uint32_t i = 0; i < count; i++) {
        term[0] = out[0];
        term[1] = out[1];
        term[2] = out[2];

        /* times 10: (x * 4 + x) * 2 */
        CALL(UInt96_Shl1, out);
        CALL(UInt96_Shl1, out);
        CALL(UInt96_Add, out, term);
        CALL(UInt96_Shl1, out);

        term[1] = 0;
        term[2] = 0;
        term[0] = (uint32_t)(int32_t)(signed char)digits[i];

        result = CALL(UInt96_Add, out, term);
    }

    while (out[2] == 0) {
        uint32_t middle = out[1];
        out[2] = middle >> 16;
        uint32_t low = out[0];
        exponent += 0xfff0;
        out[1] = (low >> 16) | (middle << 16);
        out[0] = low << 16;
        result = low << 16;
    }

    while ((out[2] & 0x8000) == 0) {
        result = CALL(UInt96_Shl1, out);
        exponent += 0xffff;
    }

    result = (result & 0xffff0000) | (exponent & 0xffff);
    FIELD(uint16_t, out, 0xa) = (uint16_t)exponent;
    return result;
}

/* the digit flag of the C library's character table */
static int IsDigitChar(uint32_t ch)
{
    if (Locale_MaxCharBytes <= 1) {
        uint8_t *tbl = (uint8_t *)(uintptr_t)Ctype_Table;
        return (tbl[ch * 2] & 4) != 0;
    }
    return CALL(Char_GetTypeMask, ch, 4) != 0;
}

static int IsExponentMarker(uint8_t ch)
{
    int8_t s = (int8_t)ch;
    return (s >= 'D' && s <= 'E') || (s >= 'd' && s <= 'e');
}

/* Parses a decimal number into the 12-byte extended float. */
GAME_FN(0x5cea18, CDECLCALL, uint32_t, Float_ParseDecimal,
        (uint8_t *out, uint32_t *endptr, uint8_t *input, uint32_t mode,
         uint32_t scale_exponent, uint32_t fraction_digits, uint32_t allow_bare_sign))
{
    uint8_t digits[25];
    uint8_t packed[12];
    uint8_t *p = input;
    uint8_t *backtrack = input;
    uint32_t state = 0;
    uint32_t signBit = 0;
    int32_t expSign = 1;
    uint32_t digitCount = 0;
    uint32_t sawDigit = 0;
    uint32_t sawPoint = 0;
    uint32_t sawExp = 0;
    uint32_t overflow = 0;
    uint32_t underflow = 0;
    uint32_t expVal = 0;
    uint32_t adjust = 0;
    uint32_t status = 0;
    uint16_t mantLow = 0;
    uint16_t expWord = 0;
    uint32_t mantMid = 0;
    uint32_t mantHigh = 0;
    uint8_t ch;

    while (*p == 0x20 || *p == 0x09 || *p == 0x0a || *p == 0x0d) {
        p++;
    }

    for (;;) {
        ch = *p;
        p++;

        switch (state) {
        case 0: {
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 3;
                p--;
                continue;
            }
            if (ch == Locale_DecimalPoint) {
                state = 5;
                continue;
            }
            if (ch == '+') {
                signBit = 0;
                state = 2;
                continue;
            }
            if (ch == '-') {
                signBit = 0x8000;
                state = 2;
                continue;
            }
            if (ch == '0') {
                state = 1;
                continue;
            }
            p--;
            goto done;
        }

        case 1: {
            sawDigit = 1;
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 3;
                p--;
                continue;
            }
            if (ch == Locale_DecimalPoint) {
                state = 4;
                continue;
            }
            if (ch == '+' || ch == '-') {
                p--;
                state = 11;
                continue;
            }
            if (ch == '0') {
                state = 1;
                continue;
            }
            if (IsExponentMarker(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto done;
        }

        case 2: {
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 3;
                p--;
                continue;
            }
            if (ch == Locale_DecimalPoint) {
                state = 5;
                continue;
            }
            if (ch == '0') {
                state = 1;
                continue;
            }
            p = backtrack;
            goto done;
        }

        case 3: {
            sawDigit = 1;
            for (;;) {
                if (!IsDigitChar(ch)) {
                    break;
                }
                if (digitCount < 0x19) {
                    digits[digitCount] = (uint8_t)(ch - 0x30);
                    digitCount++;
                } else {
                    adjust++;
                }
                ch = *p;
                p++;
            }
            if (ch == Locale_DecimalPoint) {
                state = 4;
                continue;
            }
            if (ch == '+' || ch == '-') {
                p--;
                state = 11;
                continue;
            }
            if (IsExponentMarker(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto done;
        }

        case 4: {
            sawDigit = 1;
            sawPoint = 1;
            if (digitCount == 0) {
                while (ch == '0') {
                    adjust--;
                    ch = *p;
                    p++;
                }
            }
            for (;;) {
                if (!IsDigitChar(ch)) {
                    break;
                }
                if (digitCount < 0x19) {
                    digits[digitCount] = (uint8_t)(ch - 0x30);
                    digitCount++;
                    adjust--;
                }
                ch = *p;
                p++;
            }
            if (ch == '+' || ch == '-') {
                p--;
                state = 11;
                continue;
            }
            if (IsExponentMarker(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto done;
        }

        case 5: {
            sawPoint = 1;
            if (IsDigitChar(ch)) {
                state = 4;
                p--;
                continue;
            }
            p = backtrack;
            goto done;
        }

        case 6: {
            backtrack = p - 2;
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 9;
                p--;
                continue;
            }
            if (ch == '+') {
                state = 7;
                continue;
            }
            if (ch == '-') {
                expSign = -1;
                state = 7;
                continue;
            }
            if (ch == '0') {
                state = 8;
                continue;
            }
            p = backtrack;
            goto done;
        }

        case 7: {
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 9;
                p--;
                continue;
            }
            if (ch == '0') {
                state = 8;
                continue;
            }
            p = backtrack;
            goto done;
        }

        case 8: {
            sawExp = 1;
            while (ch == '0') {
                ch = *p;
                p++;
            }
            int8_t s = (int8_t)ch;
            if (s < '1' || s > '9') {
                p--;
                goto done;
            }
            state = 9;
            p--;
            continue;
        }

        case 9: {
            sawExp = 1;
            uint32_t exp = 0;
            for (;;) {
                if (!IsDigitChar(ch)) {
                    break;
                }
                uint32_t c = (uint32_t)(int32_t)(int8_t)ch;
                exp = c + exp * 10u - 0x30u;
                if ((int32_t)exp > 0x1450) {
                    exp = 0x1451;
                    break;
                }
                ch = *p;
                p++;
            }
            expVal = exp;
            while (IsDigitChar(ch)) {
                ch = *p;
                p++;
            }
            p--;
            goto done;
        }

        case 11: {
            if (allow_bare_sign == 0) {
                p--;
                goto done;
            }
            backtrack = p - 1;
            if (ch == '+') {
                state = 7;
                continue;
            }
            if (ch == '-') {
                expSign = -1;
                state = 7;
                continue;
            }
            p = backtrack;
            goto done;
        }

        default:
            goto done;
        }
    }

done:
    *endptr = (uint32_t)(uintptr_t)p;

    if (sawDigit == 0) {
        mantLow = 0;
        expWord = 0;
        mantMid = 0;
        mantHigh = 0;
        status = 4;
        goto finish;
    }

    if (digitCount > 0x18) {
        if ((int8_t)digits[23] >= 5) {
            digits[23] = (uint8_t)(digits[23] + 1);
        }
        digitCount = 0x18;
        adjust++;
    }

    while (digitCount > 0 && digits[digitCount - 1] == 0) {
        digitCount--;
        adjust++;
    }

    if (digitCount == 0) {
        mantLow = 0;
        expWord = 0;
        mantMid = 0;
        mantHigh = 0;
        goto check_special;
    }

    CALL(Float12_PackDigits, (uint32_t)(uintptr_t)digits, digitCount,
                     (uint32_t)(uintptr_t)packed);

    {
        uint32_t power = expVal;
        if (expSign < 0) {
            power = 0u - power;
        }
        power += adjust;
        if (sawExp == 0) {
            power += scale_exponent;
        }
        if (sawPoint == 0) {
            power -= fraction_digits;
        }

        int32_t spower = (int32_t)power;
        if (spower > 0x1450) {
            overflow = 1;
            goto check_special;
        }
        if (spower < -0x1450) {
            underflow = 1;
            goto check_special;
        }

        CALL(Float12_MultiplyPow10, (uint32_t)(uintptr_t)packed, power, mode);

        mantLow = FIELD(uint16_t, packed, 0);
        mantMid = FIELD(uint32_t, packed, 2);
        mantHigh = FIELD(uint32_t, packed, 6);
        expWord = FIELD(uint16_t, packed, 10);
    }

check_special:
    if (overflow != 0) {
        mantLow = 0;
        expWord = 0x7fff;
        mantMid = 0;
        mantHigh = 0x80000000u;
        status = 2;
    } else if (underflow != 0) {
        mantLow = 0;
        expWord = 0;
        mantMid = 0;
        mantHigh = 0;
        status = 1;
    }

finish:
    FIELD(uint32_t, out, 6) = mantHigh;
    FIELD(uint32_t, out, 2) = mantMid;
    FIELD(uint16_t, out, 0xa) = (uint16_t)(expWord | signBit);
    FIELD(uint16_t, out, 0) = mantLow;
    return status;
}

/* the CRT's STRFLT: the digits of a number and where the point goes */
typedef struct {
    int16_t exponent;
    char sign;
    uint8_t length;
    char digits[];
} Digits;

/* Formats an internal extended-precision value into the CRT decimal digit/exponent buffer. */
GAME_FN(0x5ceee9, CDECLCALL, uint32_t, Float_ExtendedToDigits, (uint32_t mant_lo, uint32_t mant_hi,
    uint32_t exp_sign, int32_t precision, uint32_t flags, uint8_t *out)) {
    uint8_t tenth[12];
    uint8_t work[12];
    uint32_t exponent = exp_sign & 0x7fffu;
    uint32_t sign = exp_sign & 0x8000u;

    /* 0.1 in extended precision, brings a value of 10 or more into [1, 10) */
    tenth[0] = 0xcc; tenth[1] = 0xcc; tenth[2] = 0xcc; tenth[3] = 0xcc;
    tenth[4] = 0xcc; tenth[5] = 0xcc; tenth[6] = 0xcc; tenth[7] = 0xcc;
    tenth[8] = 0xcc; tenth[9] = 0xcc; tenth[10] = 0xfb; tenth[11] = 0x3f;

    if (sign != 0) {
        ((Digits *)out)->sign = '-';
    } else {
        ((Digits *)out)->sign = ' ';
    }

    if (exponent == 0 && mant_hi == 0 && mant_lo == 0) {
        goto zero_output;
    }

    if (exponent == 0x7fff) {
        const uint8_t *text;
        uint8_t len;

        ((Digits *)out)->exponent = 1;

        if ((mant_hi == 0x80000000u && mant_lo == 0) || (mant_hi & 0x40000000u) != 0) {
            if (sign != 0 && mant_hi == 0xc0000000u) {
                if (mant_lo != 0) {
                    text = (const uint8_t *)STR(0x5dea24, "1#QNAN");
                    len = 6;
                } else {
                    text = (const uint8_t *)STR(0x5dea34, "1#IND");
                    len = 5;
                }
            } else {
                if (mant_hi == 0x80000000u && mant_lo == 0) {
                    text = (const uint8_t *)STR(0x5dea2c, "1#INF");
                    len = 5;
                } else {
                    text = (const uint8_t *)STR(0x5dea24, "1#QNAN");
                    len = 6;
                }
            }
        } else {
            text = (const uint8_t *)STR(0x5dea3c, "1#SNAN");
            len = 6;
        }

        CALL(Crt_StrCopy, out + 4, text);
        ((Digits *)out)->length = len;
        return 0;
    }

    /* rough decimal exponent of the value, from a fixed-point magic formula */
    {
        uint32_t lo = exponent;
        uint32_t top = mant_hi >> 24;
        uint32_t lo_mul = lo * 0x4d10u;
        uint32_t hi = lo >> 8;
        uint32_t hi_mul = (hi + top * 2u) * 0x4du;
        uint32_t sum = hi_mul + lo_mul - 0x134312f4u;
        int32_t decimal_exponent = ((int32_t)sum) >> 16;

        FIELD(uint16_t, work, 0) = 0;
        FIELD(uint16_t, work, 10) = (uint16_t)exponent;
        FIELD(uint32_t, work, 6) = mant_hi;
        FIELD(uint32_t, work, 2) = mant_lo;

        CALL(Float12_MultiplyPow10, work, (uint32_t)(-(int32_t)(int16_t)decimal_exponent), 1);

        if ((uint16_t)FIELD(uint16_t, work, 10) >= 0x3fff) {
            decimal_exponent++;
            CALL(Float12_Multiply, work, tenth);
        }

        ((Digits *)out)->exponent = (uint16_t)decimal_exponent;

        {
            int32_t digit_count;
            int32_t binary_exponent;
            int32_t total_digits;
            uint8_t *next_digit;
            uint8_t last_digit;
            uint8_t *last;

            if ((flags & 1u) != 0) {
                digit_count = precision + (int32_t)(int16_t)decimal_exponent;
                if (digit_count <= 0) {
                    goto zero_output;
                }
            } else {
                digit_count = precision;
            }

            if (digit_count > 21) {
                digit_count = 21;
            }

            /* the value now lies in [1, 10); scale it to the top of the 96 bits, one decimal digit per step */
            binary_exponent = (int32_t)(uint16_t)FIELD(uint16_t, work, 10) - 0x3ffe;
            FIELD(uint16_t, work, 10) = 0;

            for (int i = 0; i < 8; i++) {
                CALL(UInt96_Shl1, work);
            }

            if (binary_exponent < 0) {
                uint32_t n = ((uint32_t)(-binary_exponent)) & 0xffu;
                while (n != 0) {
                    CALL(UInt96_Shr1, work);
                    n--;
                }
            }

            total_digits = digit_count + 1;
            next_digit = out + 4;

            if (total_digits > 0) {
                int32_t remaining = total_digits;
                uint8_t doubled[12];

                do {
                    FIELD(uint32_t, doubled, 0) = FIELD(uint32_t, work, 0);
                    FIELD(uint32_t, doubled, 4) = FIELD(uint32_t, work, 4);
                    FIELD(uint32_t, doubled, 8) = FIELD(uint32_t, work, 8);

                    /* times 10 is (x * 4 + x) * 2 */
                    CALL(UInt96_Shl1, work);
                    CALL(UInt96_Shl1, work);
                    CALL(UInt96_Add, work, doubled);
                    CALL(UInt96_Shl1, work);

                    {
                        uint8_t digit = work[11];
                        work[11] = 0;
                        *next_digit = (uint8_t)(digit + '0');
                    }

                    next_digit++;
                    remaining--;
                } while (remaining != 0);
            }

            /* one digit more than asked for was made, to round by */
            last_digit = *(next_digit - 1);
            last = next_digit - 2;

            if ((int8_t)last_digit < '5') {
                for (;;) {
                    if (last < out + 4) {
                        goto zero_output;
                    }
                    if (*last != '0') {
                        break;
                    }
                    last--;
                }
                goto finalize;
            } else {
                uint8_t *first = out + 4;

                while (last >= first && *last == '9') {
                    *last = '0';
                    last--;
                }

                if (last < first) {
                    last++;
                    ((Digits *)out)->exponent++;
                }

                (*last) = (uint8_t)(*last + 1);
            }

finalize:
            {
                uint8_t len = (uint8_t)((last - out) - 3);
                ((Digits *)out)->length = len;
                out[4 + (int8_t)len] = 0;
                return 1;
            }
        }
    }

zero_output:
    ((Digits *)out)->exponent = 0;
    ((Digits *)out)->sign = ' ';
    ((Digits *)out)->length = 1;
    out[4] = '0';
    out[5] = 0;
    return 1;
}

typedef struct __attribute__((packed)) {
    union {
        uint32_t word[3];
        uint8_t byte[12];
        struct __attribute__((packed)) {
            uint16_t extra;
            uint32_t low;
            uint32_t middle;
            uint16_t top;
        };
    };
    int left;   /* a carry out of the top would count here, like in the original (real numbers never do that) */
} Product;

/* the C library's __ld12mul: a *= b for its 96-bit numbers (80 bits, then 15 of exponent and the sign) */
GAME_FN(0x5cf57f, CDECLCALL, void, Float12_Multiply, (uint8_t *a, const uint8_t *b)) {
    Product product = { { { 0, 0, 0 } } };
    uint16_t sign = (FIELD(uint16_t, a, 10) ^ FIELD(uint16_t, b, 10)) & 0x8000;
    uint16_t exponent_a = FIELD(uint16_t, a, 10) & 0x7fff;
    uint16_t exponent_b = FIELD(uint16_t, b, 10) & 0x7fff;
    uint16_t exponent = exponent_a + exponent_b;

    if (exponent_a == 0x7fff || exponent_b == 0x7fff || exponent > 0xbffd) {
        goto infinite;
    }
    if (exponent <= 0x3fbf) {
        goto zero;
    }
    if (exponent_a == 0) {
        exponent++;
        if (!(FIELD(uint32_t, a, 8) & 0x7fffffff) && !FIELD(uint32_t, a, 4) && !FIELD(uint32_t, a, 0)) {
            FIELD(uint16_t, a, 10) = 0;
            return;
        }
    }
    if (exponent_b == 0) {
        exponent++;
        if (!(FIELD(uint32_t, b, 8) & 0x7fffffff) && !FIELD(uint32_t, b, 4) && !FIELD(uint32_t, b, 0)) {
            goto zero;
        }
    }

    /* long multiplication, 16 bits at a time, without the parts that are too small to matter */
    for (int i = 0; i < 5; i++) {
        product.left = 5 - i;
        for (int j = 0; product.left; j++, product.left--) {
            uint32_t *sum = (uint32_t *)(product.byte + 2 * i);
            uint32_t term = FIELD(uint16_t, a, 2 * (i + j)) * (uint32_t)FIELD(uint16_t, b, 8 - 2 * j);
            if (CALL(UInt96_AddWord, *sum, term, sum)) {
                ++*(uint16_t *)(sum + 1);
            }
        }
    }
    exponent += 0xc002;
    while ((int16_t)exponent > 0 && !(product.byte[11] & 0x80)) {
        CALL(UInt96_Shl1, &product);
        exponent--;
    }
    if ((int16_t)exponent <= 0) {
        int lost = 0;
        for (exponent--; (int16_t)exponent < 0; exponent++) {
            lost |= product.byte[0] & 1;
            CALL(UInt96_Shr1, &product);
        }
        product.byte[0] |= lost;
    }

    if ((product.extra > 0x8000 || (product.word[0] & 0x1ffff) == 0x18000)
        && ++product.low == 0 && ++product.middle == 0 && ++product.top == 0) {
        exponent++;
        product.top = 0x8000;
    }
    if (exponent >= 0x7fff) {
        goto infinite;
    }
    FIELD(uint32_t, a, 0) = product.low;
    FIELD(uint32_t, a, 4) = product.middle;
    FIELD(uint16_t, a, 8) = product.top;
    FIELD(uint16_t, a, 10) = exponent | sign;
    return;

infinite:
    FIELD(uint32_t, a, 0) = 0;
    FIELD(uint32_t, a, 4) = 0;
    FIELD(uint32_t, a, 8) = sign ? 0xffff8000 : 0x7fff8000;
    return;
zero:
    FIELD(uint32_t, a, 0) = 0;
    FIELD(uint32_t, a, 4) = 0;
    FIELD(uint32_t, a, 8) = 0;
}

/* __multtenpow12: scales the 12-byte long double at out by 10^power, one octal digit of the power at a time */
GAME_FN(0x5cf79f, CDECLCALL, void, Float12_MultiplyPow10, (uint16_t *out, int32_t power, int32_t keep)) {
    uint32_t table = ADDR(Float12_Pow10Positive) - 0x60;   /* 10^(1..7), then 10^(8..56) and so on, 0x54 bytes per octal digit */

    if (power == 0) return;
    if (power < 0) {
        power = (int32_t)(0u - (uint32_t)power);
        table = ADDR(Float12_Pow10Negative) - 0x60;
    }
    if (keep == 0) *out = 0;

    while (power != 0) {
        uint32_t digit = (uint32_t)power & 7;
        table += 0x54;
        power >>= 3;
        if (digit == 0) continue;

        uint32_t factor = table + digit * 12;
        uint8_t copy[12];
        if (GAME_VAR(uint16_t, factor) >= 0x8000) {
            for (int i = 0; i < 12; i++) copy[i] = GAME_VAR(uint8_t, factor + i);
            FIELD(uint32_t, copy, 2) -= 1;
            factor = (uint32_t)(uintptr_t)copy;
        }
        CALL(Float12_Multiply, out, factor);
    }
}
