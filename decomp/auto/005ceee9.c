#include "../decomp.h"

/* Formats an internal extended-precision value into the CRT decimal digit/exponent buffer. */
GAME_FN(0x5ceee9, CDECLCALL, uint32_t, Float_ExtendedToDigits, (uint32_t mant_lo, uint32_t mant_hi, uint32_t exp_sign, int32_t precision, uint32_t flags, uint8_t *out)) {
    uint8_t ten[12];
    uint8_t work[12];
    uint32_t exponent = exp_sign & 0x7fffu;
    uint32_t sign = exp_sign & 0x8000u;

    /* 0.8, the factor for normalizing the mantissa into [1, 10) */
    ten[0] = 0xcc; ten[1] = 0xcc; ten[2] = 0xcc; ten[3] = 0xcc;
    ten[4] = 0xcc; ten[5] = 0xcc; ten[6] = 0xcc; ten[7] = 0xcc;
    ten[8] = 0xcc; ten[9] = 0xcc; ten[10] = 0xfb; ten[11] = 0x3f;

    if (sign != 0) {
        out[2] = '-';
    } else {
        out[2] = ' ';
    }

    if (exponent == 0 && mant_hi == 0 && mant_lo == 0) {
        goto zero_output;
    }

    if (exponent == 0x7fff) {
        const uint8_t *text;
        uint8_t len;

        FIELD(uint16_t, out, 0) = 1;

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
        out[3] = len;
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
        int32_t exp_result = ((int32_t)sum) >> 16;

        FIELD(uint16_t, work, 0) = 0;
        FIELD(uint16_t, work, 10) = (uint16_t)exponent;
        FIELD(uint32_t, work, 6) = mant_hi;
        FIELD(uint32_t, work, 2) = mant_lo;

        CALL(Float12_MultiplyPow10, work, (uint32_t)(-(int32_t)(int16_t)exp_result), 1);

        if ((uint16_t)FIELD(uint16_t, work, 10) >= 0x3fff) {
            exp_result++;
            CALL(Float12_Multiply, work, ten);
        }

        FIELD(uint16_t, out, 0) = (uint16_t)exp_result;

        {
            int32_t digit_count;
            int32_t delta;
            int32_t total_digits;
            uint8_t *out_digit;
            uint8_t last_digit;
            uint8_t *round_ptr;

            if ((flags & 1u) != 0) {
                digit_count = precision + (int32_t)(int16_t)exp_result;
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
            delta = (int32_t)(uint16_t)FIELD(uint16_t, work, 10) - 0x3ffe;
            FIELD(uint16_t, work, 10) = 0;

            for (int i = 0; i < 8; i++) {
                CALL(UInt96_Shl1, work);
            }

            if (delta < 0) {
                uint32_t n = ((uint32_t)(-delta)) & 0xffu;
                while (n != 0) {
                    CALL(UInt96_Shr1, work);
                    n--;
                }
            }

            total_digits = digit_count + 1;
            out_digit = out + 4;

            if (total_digits > 0) {
                int32_t remaining = total_digits;
                uint8_t temp[12];

                do {
                    FIELD(uint32_t, temp, 0) = FIELD(uint32_t, work, 0);
                    FIELD(uint32_t, temp, 4) = FIELD(uint32_t, work, 4);
                    FIELD(uint32_t, temp, 8) = FIELD(uint32_t, work, 8);

                    CALL(UInt96_Shl1, work);
                    CALL(UInt96_Shl1, work);
                    CALL(UInt96_Add, work, temp);
                    CALL(UInt96_Shl1, work);

                    {
                        uint8_t digit = work[11];
                        work[11] = 0;
                        *out_digit = (uint8_t)(digit + '0');
                    }

                    out_digit++;
                    remaining--;
                } while (remaining != 0);
            }

            last_digit = *(out_digit - 1);
            round_ptr = out_digit - 2;

            if ((int8_t)last_digit < '5') {
                for (;;) {
                    if (round_ptr < out + 4) {
                        goto zero_output;
                    }
                    if (*round_ptr != '0') {
                        break;
                    }
                    round_ptr--;
                }
                goto finalize;
            } else {
                uint8_t *first = out + 4;

                while (round_ptr >= first && *round_ptr == '9') {
                    *round_ptr = '0';
                    round_ptr--;
                }

                if (round_ptr < first) {
                    round_ptr++;
                    FIELD(uint16_t, out, 0) = (uint16_t)(FIELD(uint16_t, out, 0) + 1);
                }

                (*round_ptr) = (uint8_t)(*round_ptr + 1);
            }

finalize:
            {
                uint8_t len = (uint8_t)((round_ptr - out) - 3);
                out[3] = len;
                out[4 + (int8_t)len] = 0;
                return 1;
            }
        }
    }

zero_output:
    FIELD(uint16_t, out, 0) = 0;
    out[2] = ' ';
    out[3] = 1;
    out[4] = '0';
    out[5] = 0;
    return 1;
}
