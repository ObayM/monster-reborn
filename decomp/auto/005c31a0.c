#include "../decomp.h"

/* Multibyte-aware bounded string copy with CRT locking and zero padding. */
GAME_FN(0x5c31a0, CDECLCALL, uint32_t, Mbsncpy_5c31a0, (uint8_t *dest, const uint8_t *src, uint32_t count)) {
    if (GAME_VAR(uint32_t, 0xa5972c) == 0) {
        return CALL(strncpy_5c3700, dest, src, count);
    }

    CALL(CrtLock_5c646e, 0x19);

    uint32_t rem = count;
    uint8_t *d = dest;
    const uint8_t *s = src;

    while (rem != 0) {
        uint8_t b = *s;
        rem--;
        uint8_t lead = ((const uint8_t *)0xa59841)[b];
        *d = b;

        if ((lead & 4) == 0) {
            d++;
            s++;
            if (b == 0) {
                break;
            }
        } else {
            d++;
            s++;
            if (rem == 0) {
                d[-1] = 0;
                break;
            }

            uint8_t b2 = *s;
            rem--;
            *d = b2;
            d++;
            s++;
            if (b2 == 0) {
                d[-2] = 0;
                break;
            }
        }
    }

    if (rem != 0) {
        for (uint32_t i = 0; i < rem; i++) {
            d[i] = 0;
        }
    }

    CALL(LeaveCriticalSectionByIndex_5c64cf, 0x19);
    return (uint32_t)dest;
}
