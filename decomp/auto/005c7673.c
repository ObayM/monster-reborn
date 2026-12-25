#include "../decomp.h"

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
