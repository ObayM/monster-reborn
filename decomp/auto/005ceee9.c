#include "../decomp.h"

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
