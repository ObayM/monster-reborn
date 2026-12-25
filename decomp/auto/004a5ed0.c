#include "../decomp.h"

/* wildcard string match where '*' and '?' are honoured in both strings, case-insensitive via toupper_5c517f */
GAME_FN(0x4a5ed0, CDECLCALL, uint8_t, WildcardMatch_4a5ed0, (const char *a, const char *b)) {
    for (;;) {
        if (*a == '*') {
            a++;
            if ((uint8_t)CALL(WildcardMatch_4a5ed0, a, b)) return 1;
            for (;;) {
                char c = *b;
                b++;
                if (c == 0) return 0;
                if ((uint8_t)CALL(WildcardMatch_4a5ed0, a, b)) return 1;
            }
        }
        if (*b == '*') {
            b++;
            if ((uint8_t)CALL(WildcardMatch_4a5ed0, a, b)) return 1;
            for (;;) {
                char c = *a;
                a++;
                if (c == 0) return 0;
                if ((uint8_t)CALL(WildcardMatch_4a5ed0, a, b)) return 1;
            }
        }
        {
            uint32_t r1 = CALL(toupper_5c517f, (int32_t)*a);
            uint32_t r2 = CALL(toupper_5c517f, (int32_t)*b);
            if (r1 != r2 && *a != '?' && *b != '?') return 0;
        }
        if (*a == 0) {
            if (*b == 0) return 1;
            return 0;
        }
        if (*b == 0) return 0;
        a++;
        b++;
    }
}
