#include "../decomp.h"

/* counts leading ASCII letters in a string */
GAME_FN(0x5c9b26, CDECLCALL, int32_t, StrCountLeadingAlpha_5c9b26, (const char *s)) {
    int32_t n = 0;
    for (;;) {
        char c = *s;
        s++;
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            break;
        n++;
    }
    return n;
}
