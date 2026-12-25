#include "../decomp.h"

/* strnlen: the length of the string, capped at n. When the cap runs out the byte at s[n]
 * is still looked at, so the read stays even though it cannot change the answer */
GAME_FN(0x5cfa98, CDECLCALL, int32_t, Crt_StrNLen, (const char *s, int32_t n)) {
    const char *p = s;
    int32_t left = n;
    while (left != 0 && *p != '\0') {
        p++;
        left--;
    }
    if (*p != '\0') return n;
    return (int32_t)(p - s);
}
