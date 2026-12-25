#include "../decomp.h"

/* compares str with the text at *pp case-insensitively; on a full match moves *pp past it */
GAME_FN(0x560460, CDECLCALL, uint8_t, Parse_Match, (char **pp, const char *str)) {
    char *cur;
    if (str == NULL) {
        return 0;
    }
    cur = *pp;
    CALL(Parse_SkipSpace, &cur);
    for (;;) {
        char want = *str;
        char have;
        int32_t a, b;
        if (want == 0) {
            *pp = cur;
            return 1;
        }
        have = *cur;
        cur++;
        str++;
        a = (int32_t)CALL(Crt_ToUpper, (int32_t)want);
        b = (int32_t)CALL(Crt_ToUpper, (int32_t)have);
        if (a != b) {
            return 0;
        }
    }
}
