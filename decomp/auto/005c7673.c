#include "../decomp.h"

/* formats a number body into a buffer, placing decimal separator and zero-fill padding */
GAME_FN(0x5c7673, CDECLCALL, char *, FormatFixed_5c7673, (char *out, int32_t frac, int32_t *spec, uint32_t flag))
{
    uint32_t lsb = (uint32_t)spec[1] - 1u;

    if ((uint8_t)flag != 0 && lsb == (uint32_t)frac) {
        uint32_t p = (uint32_t)(uintptr_t)out + lsb + (spec[0] == 0x2d ? 1u : 0u);
        *(uint8_t *)(uintptr_t)p = 0x30;
        *(uint8_t *)(uintptr_t)(p + 1u) = 0;
    }

    uint8_t *dst;
    if (spec[0] == 0x2d) {
        *(uint8_t *)out = '-';
        dst = (uint8_t *)out + 1;
    } else {
        dst = (uint8_t *)out;
    }

    int32_t prec = spec[1];
    if (prec > 0) {
        dst += prec;
    } else {
        CALL_CDECL(0x5c77fe, (uint32_t)(uintptr_t)dst, 1);
        *dst = 0x30;
        dst++;
    }

    if (frac > 0) {
        CALL_CDECL(0x5c77fe, (uint32_t)(uintptr_t)dst, 1);
        *dst = GAME_VAR(uint8_t, 0x5f11f8);
        int32_t p = spec[1];
        dst++;
        if (p < 0) {
            int32_t np = (int32_t)(0u - (uint32_t)p);
            if ((uint8_t)flag != 0 || frac >= np) {
                frac = np;
                CALL_CDECL(0x5c77fe, (uint32_t)(uintptr_t)dst, (uint32_t)frac);
                CALL_CDECL(0x5c9b50, (uint32_t)(uintptr_t)dst, 0x30, (uint32_t)frac);
            }
        }
    }

    return out;
}
