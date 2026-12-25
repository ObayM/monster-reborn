#include "../decomp.h"

/* Formats an internal extended-precision value into the CRT decimal digit/exponent buffer. */
GAME_FN(0x5ceee9, CDECLCALL, uint32_t, Float_ExtendedToDigits, (uint32_t p1, uint32_t p2, uint32_t p3, int32_t p4, uint32_t p5, uint8_t *out)) {
    uint8_t ten[12];
    uint8_t work[12];
    uint32_t exp = p3 & 0x7fffu;
    uint32_t sign = p3 & 0x8000u;

    ten[0] = 0xcc; ten[1] = 0xcc; ten[2] = 0xcc; ten[3] = 0xcc;
    ten[4] = 0xcc; ten[5] = 0xcc; ten[6] = 0xcc; ten[7] = 0xcc;
    ten[8] = 0xcc; ten[9] = 0xcc; ten[10] = 0xfb; ten[11] = 0x3f;

    if (sign != 0) {
        out[2] = 0x2d;
    } else {
        out[2] = 0x20;
    }

    if (exp == 0 && p2 == 0 && p1 == 0) {
        goto zero_output;
    }

    if (exp == 0x7fff) {
        const uint8_t *s;
        uint8_t len;

        FIELD(uint16_t, out, 0) = 1;

        if ((p2 == 0x80000000u && p1 == 0) || (p2 & 0x40000000u) != 0) {
            if (sign != 0 && p2 == 0xc0000000u) {
                if (p1 != 0) {
                    s = (const uint8_t *)STR(0x5dea24, "1#QNAN"); /* "1#QNAN" */
                    len = 6;
                } else {
                    s = (const uint8_t *)STR(0x5dea34, "1#IND"); /* "1#IND" */
                    len = 5;
                }
            } else {
                if (p2 == 0x80000000u && p1 == 0) {
                    s = (const uint8_t *)STR(0x5dea2c, "1#INF"); /* "1#INF" */
                    len = 5;
                } else {
                    s = (const uint8_t *)STR(0x5dea24, "1#QNAN"); /* "1#QNAN" */
                    len = 6;
                }
            }
        } else {
            s = (const uint8_t *)STR(0x5dea3c, "1#SNAN"); /* "1#SNAN" */
            len = 6;
        }

        CALL(Crt_StrCopy, out + 4, s);
        out[3] = len;
        return 0;
    }

    {
        uint32_t eax = exp;
        uint32_t ecx = p2 >> 24;
        uint32_t eaxmul = eax * 0x4d10u;
        uint32_t esi_hi = eax >> 8;
        uint32_t ecx2 = (esi_hi + ecx * 2u) * 0x4du;
        uint32_t sum = ecx2 + eaxmul - 0x134312f4u;
        int32_t exp_result = ((int32_t)sum) >> 16;

        FIELD(uint16_t, work, 0) = 0;
        FIELD(uint16_t, work, 10) = (uint16_t)exp;
        FIELD(uint32_t, work, 6) = p2;
        FIELD(uint32_t, work, 2) = p1;

        CALL(Float12_MultiplyPow10, work, (uint32_t)(-(int32_t)(int16_t)exp_result), 1);

        if ((uint16_t)FIELD(uint16_t, work, 10) >= 0x3fff) {
            exp_result++;
            CALL(Float12_Multiply, work, ten);
        }

        FIELD(uint16_t, out, 0) = (uint16_t)exp_result;

        {
            int32_t edi;
            int32_t delta;
            int32_t count;
            uint8_t *outp;
            uint8_t last;
            uint8_t *p;

            if ((p5 & 1u) != 0) {
                edi = p4 + (int32_t)(int16_t)exp_result;
                if (edi <= 0) {
                    goto zero_output;
                }
            } else {
                edi = p4;
            }

            if (edi > 0x15) {
                edi = 0x15;
            }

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

            count = edi + 1;
            outp = out + 4;

            if (count > 0) {
                int32_t remaining = count;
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
                        uint8_t d = work[11];
                        work[11] = 0;
                        *outp = (uint8_t)(d + 0x30);
                    }

                    outp++;
                    remaining--;
                } while (remaining != 0);
            }

            last = *(outp - 1);
            p = outp - 2;

            if ((int8_t)last < 0x35) {
                for (;;) {
                    if (p < out + 4) {
                        goto zero_output;
                    }
                    if (*p != 0x30) {
                        break;
                    }
                    p--;
                }
                goto finalize;
            } else {
                uint8_t *first = out + 4;

                while (p >= first && *p == 0x39) {
                    *p = 0x30;
                    p--;
                }

                if (p < first) {
                    p++;
                    FIELD(uint16_t, out, 0) = (uint16_t)(FIELD(uint16_t, out, 0) + 1);
                }

                (*p) = (uint8_t)(*p + 1);
            }

finalize:
            {
                uint8_t len = (uint8_t)((p - out) - 3);
                out[3] = len;
                out[4 + (int8_t)len] = 0;
                return 1;
            }
        }
    }

zero_output:
    FIELD(uint16_t, out, 0) = 0;
    out[2] = 0x20;
    out[3] = 1;
    out[4] = 0x30;
    out[5] = 0;
    return 1;
}
