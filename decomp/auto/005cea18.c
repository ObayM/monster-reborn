#include "../decomp.h"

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
