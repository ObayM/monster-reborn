#include "../decomp.h"

/* case-insensitive match of str against the text at *pp (after a skip helper); on full match advances *pp, returns 1 */
GAME_FN(0x560460, CDECLCALL, uint8_t, StrMatchAdvance_560460, (char **pp, const char *str)) {
    char *cur;
    if (str == 0) {
        return 0;
    }
    cur = *pp;
    CALL(SkipSpace_5604d0, &cur);
    for (;;) {
        char c1 = *str;
        char c2;
        int32_t a, b;
        if (c1 == 0) {
            *pp = cur;
            return 1;
        }
        c2 = *cur;
        cur++;
        str++;
        a = (int32_t)CALL(toupper_5c517f, (int32_t)c1);
        b = (int32_t)CALL(toupper_5c517f, (int32_t)c2);
        if (a != b) {
            return 0;
        }
    }
}
