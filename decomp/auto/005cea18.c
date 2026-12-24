#include "../decomp.h"

static int charClass4_(uint32_t ch)
{
    if (GAME_VAR(int32_t, 0x5f11f4) <= 1) {
        uint8_t *tbl = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f0fe8);
        return (tbl[ch * 2] & 4) != 0;
    }
    return CALL_CDECL(0x5c7b09, ch, 4) != 0;
}

static int isExpMarker_(uint8_t ch)
{
    int8_t s = (int8_t)ch;
    return (s >= 'D' && s <= 'E') || (s >= 'd' && s <= 'e');
}

/* parses a decimal number into a 12-byte extended-float structure */
GAME_FN(0x5cea18, CDECLCALL, uint32_t, ParseFloat12_5cea18,
        (uint8_t *out, uint32_t *endptr, uint8_t *input, uint32_t mode,
         uint32_t p5, uint32_t p6, uint32_t p7))
{
    uint8_t digits[25];
    uint8_t temp[12];
    uint8_t *p = input;
    uint8_t *p_marker = input;
    uint32_t state = 0;
    uint32_t signMask = 0;
    int32_t expSign = 1;
    uint32_t count = 0;
    uint32_t valid = 0;
    uint32_t flagDec = 0;
    uint32_t flagExp = 0;
    uint32_t overflow = 0;
    uint32_t underflow = 0;
    uint32_t expVal = 0;
    uint32_t adjust = 0;
    uint32_t status = 0;
    uint16_t r_dx = 0;
    uint16_t r_ax = 0;
    uint32_t r_bx = 0;
    uint32_t r_si = 0;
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
            if (ch == GAME_VAR(uint8_t, 0x5f11f8)) {
                state = 5;
                continue;
            }
            if (ch == '+') {
                signMask = 0;
                state = 2;
                continue;
            }
            if (ch == '-') {
                signMask = 0x8000;
                state = 2;
                continue;
            }
            if (ch == '0') {
                state = 1;
                continue;
            }
            p--;
            goto end_label;
        }

        case 1: {
            valid = 1;
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 3;
                p--;
                continue;
            }
            if (ch == GAME_VAR(uint8_t, 0x5f11f8)) {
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
            if (isExpMarker_(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto end_label;
        }

        case 2: {
            int8_t s = (int8_t)ch;
            if (s >= '1' && s <= '9') {
                state = 3;
                p--;
                continue;
            }
            if (ch == GAME_VAR(uint8_t, 0x5f11f8)) {
                state = 5;
                continue;
            }
            if (ch == '0') {
                state = 1;
                continue;
            }
            p = p_marker;
            goto end_label;
        }

        case 3: {
            valid = 1;
            for (;;) {
                if (!charClass4_(ch)) {
                    break;
                }
                if (count < 0x19) {
                    digits[count] = (uint8_t)(ch - 0x30);
                    count++;
                } else {
                    adjust++;
                }
                ch = *p;
                p++;
            }
            if (ch == GAME_VAR(uint8_t, 0x5f11f8)) {
                state = 4;
                continue;
            }
            if (ch == '+' || ch == '-') {
                p--;
                state = 11;
                continue;
            }
            if (isExpMarker_(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto end_label;
        }

        case 4: {
            valid = 1;
            flagDec = 1;
            if (count == 0) {
                while (ch == '0') {
                    adjust--;
                    ch = *p;
                    p++;
                }
            }
            for (;;) {
                if (!charClass4_(ch)) {
                    break;
                }
                if (count < 0x19) {
                    digits[count] = (uint8_t)(ch - 0x30);
                    count++;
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
            if (isExpMarker_(ch)) {
                state = 6;
                continue;
            }
            p--;
            goto end_label;
        }

        case 5: {
            flagDec = 1;
            if (charClass4_(ch)) {
                state = 4;
                p--;
                continue;
            }
            p = p_marker;
            goto end_label;
        }

        case 6: {
            p_marker = p - 2;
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
            p = p_marker;
            goto end_label;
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
            p = p_marker;
            goto end_label;
        }

        case 8: {
            flagExp = 1;
            while (ch == '0') {
                ch = *p;
                p++;
            }
            int8_t s = (int8_t)ch;
            if (s < '1' || s > '9') {
                p--;
                goto end_label;
            }
            state = 9;
            p--;
            continue;
        }

        case 9: {
            flagExp = 1;
            uint32_t exp = 0;
            for (;;) {
                if (!charClass4_(ch)) {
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
            while (charClass4_(ch)) {
                ch = *p;
                p++;
            }
            p--;
            goto end_label;
        }

        case 11: {
            if (p7 == 0) {
                p--;
                goto end_label;
            }
            p_marker = p - 1;
            if (ch == '+') {
                state = 7;
                continue;
            }
            if (ch == '-') {
                expSign = -1;
                state = 7;
                continue;
            }
            p = p_marker;
            goto end_label;
        }

        default:
            goto end_label;
        }
    }

end_label:
    *endptr = (uint32_t)(uintptr_t)p;

    if (valid == 0) {
        r_dx = 0;
        r_ax = 0;
        r_bx = 0;
        r_si = 0;
        status = 4;
        goto finish;
    }

    if (count > 0x18) {
        if ((int8_t)digits[23] >= 5) {
            digits[23] = (uint8_t)(digits[23] + 1);
        }
        count = 0x18;
        adjust++;
    }

    while (count > 0 && digits[count - 1] == 0) {
        count--;
        adjust++;
    }

    if (count == 0) {
        r_dx = 0;
        r_ax = 0;
        r_bx = 0;
        r_si = 0;
        goto check_special;
    }

    (void)CALL_CDECL(0x5ce951, (uint32_t)(uintptr_t)digits, count,
                     (uint32_t)(uintptr_t)temp);

    {
        uint32_t eax = expVal;
        if (expSign < 0) {
            eax = 0u - eax;
        }
        eax += adjust;
        if (flagExp == 0) {
            eax += p5;
        }
        if (flagDec == 0) {
            eax -= p6;
        }

        int32_t seax = (int32_t)eax;
        if (seax > 0x1450) {
            overflow = 1;
            goto check_special;
        }
        if (seax < -0x1450) {
            underflow = 1;
            goto check_special;
        }

        (void)CALL_CDECL(0x5cf79f, (uint32_t)(uintptr_t)temp, eax, mode);

        r_dx = FIELD(uint16_t, temp, 0);
        r_bx = FIELD(uint32_t, temp, 2);
        r_si = FIELD(uint32_t, temp, 6);
        r_ax = FIELD(uint16_t, temp, 10);
    }

check_special:
    if (overflow != 0) {
        r_dx = 0;
        r_ax = 0x7fff;
        r_bx = 0;
        r_si = 0x80000000u;
        status = 2;
    } else if (underflow != 0) {
        r_dx = 0;
        r_ax = 0;
        r_bx = 0;
        r_si = 0;
        status = 1;
    }

finish:
    FIELD(uint32_t, out, 6) = r_si;
    FIELD(uint32_t, out, 2) = r_bx;
    FIELD(uint16_t, out, 0xa) = (uint16_t)(r_ax | signMask);
    FIELD(uint16_t, out, 0) = r_dx;
    return status;
}
