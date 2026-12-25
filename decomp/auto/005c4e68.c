#include "../decomp.h"

/* CRT _xtoa: writes the digits of an unsigned value in the given radix, with an optional leading '-' */
GAME_FN(0x5c4e68, CDECLCALL, void, Crt_UintToString, (uint32_t val, char *buf, uint32_t radix, int32_t is_neg)) {
    char *first;
    char *p = buf;
    if (is_neg != 0) {
        *p = '-';
        p++;
        val = (uint32_t)(0 - val);
    }
    first = p;
    do {
        uint32_t digit = val % radix;
        val = val / radix;
        if (digit > 9) {
            *p = (char)(digit + 0x57);
        } else {
            *p = (char)(digit + 0x30);
        }
        p++;
    } while (val > 0);
    *p = '\0';
    p--;
    do {
        char t = *p;
        *p = *first;
        *first = t;
        p--;
        first++;
    } while (first < p);
}
