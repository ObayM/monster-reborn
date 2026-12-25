#include "../decomp.h"

/* wildcard string match where '*' and '?' are honoured in both strings, case-insensitive via Crt_ToUpper */
GAME_FN(0x4a5ed0, CDECLCALL, uint8_t, String_WildcardMatch, (const char *a, const char *b)) {
    for (;;) {
        if (*a == '*') {
            a++;
            if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            while (*b != 0) {
                b++;
                if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            }
            return 0;
        }
        if (*b == '*') {
            b++;
            if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            while (*a != 0) {
                a++;
                if ((uint8_t)CALL(String_WildcardMatch, a, b)) return 1;
            }
            return 0;
        }
        uint32_t upper_a = CALL(Crt_ToUpper, (int32_t)*a);
        uint32_t upper_b = CALL(Crt_ToUpper, (int32_t)*b);
        if (upper_a != upper_b && *a != '?' && *b != '?') return 0;
        if (*a == 0 || *b == 0) return *a == *b;
        a++;
        b++;
    }
}
