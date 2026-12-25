#include "../decomp.h"

/* wide-string length-with-terminator within a max count; returns count if no NUL found */
GAME_FN(0x5c4639, CDECLCALL, int32_t, String_WideLengthBounded, (uint16_t *str, int32_t count)) {
    uint16_t *p = str;
    int32_t left = count;

    if (left != 0) {
        do {
            if (*p == 0) return (int32_t)(((int32_t)((uint8_t *)p - (uint8_t *)str)) >> 1) + 1;
            p++;
            left--;
        } while (left != 0);
    }
    return count;
}
