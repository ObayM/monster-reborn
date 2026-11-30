#include "../decomp.h"

/* strnlen: length of string, capped at maxlen */
GAME_FN(0x5cfa98, CDECLCALL, int32_t, strnlen_5cfa98, (const char *s, int32_t n)) {
    const char *p = s;
    int32_t c = n - 1;
    if (n != 0) {
        while (*p != '\0') {
            int32_t old = c;
            p++;
            c--;
            if (old == 0) break;
        }
    }
    if (*p != '\0') {
        return n;
    }
    return (int32_t)(p - s);
}
