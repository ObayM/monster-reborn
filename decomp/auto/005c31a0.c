#include "../decomp.h"

/* Multibyte-aware bounded string copy with CRT locking and zero padding. */
GAME_FN(0x5c31a0, CDECLCALL, uint32_t, Multibyte_CopyN, (uint8_t *dest, const uint8_t *src, uint32_t count)) {
    if (Codepage_IsMultibyte == 0) {
        return CALL(Crt_StrNCopy, dest, src, count);
    }

    CALL(Crt_Lock, 0x19);

    uint32_t left = count;
    uint8_t *out = dest;
    const uint8_t *in = src;

    while (left != 0) {
        uint8_t b = *in;
        left--;
        uint8_t lead = ((const uint8_t *)0xa59841)[b];
        *out = b;

        if ((lead & 4) == 0) {
            out++;
            in++;
            if (b == 0) {
                break;
            }
        } else {
            out++;
            in++;
            if (left == 0) {
                out[-1] = 0;
                break;
            }

            uint8_t b2 = *in;
            left--;
            *out = b2;
            out++;
            in++;
            if (b2 == 0) {
                out[-2] = 0;
                break;
            }
        }
    }

    if (left != 0) {
        for (uint32_t i = 0; i < left; i++) {
            out[i] = 0;
        }
    }

    CALL(Crt_Unlock, 0x19);
    return (uint32_t)dest;
}
