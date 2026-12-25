#include "../decomp.h"

/* std::string::find(const char *s, size_type pos, size_type n) */
GAME_FN(0x4127a0, THISCALL, uint32_t, String_Find, (uint8_t *self, const char *s, uint32_t pos, uint32_t n)) {
    uint32_t len;
    uint32_t count;
    const char *p;
    const char *found;
    uint32_t i;
    int eq;

    if (n == 0 && pos <= FIELD(uint32_t, self, 8)) {
        return pos;
    }
    len = FIELD(uint32_t, self, 8);
    if (pos < len && n <= len - pos) {
        count = (len - pos) + (1 - n);
        p = (const char *)(FIELD(uint32_t, self, 4) + pos);
        for (;;) {
            found = (const char *)CALL(memchr_5c3d10, p, (int32_t)(int8_t)*s, count);
            if (found == NULL) {
                break;
            }
            eq = 1;
            for (i = 0; i < n; i++) {
                if (found[i] != s[i]) {
                    eq = 0;
                    break;
                }
            }
            if (eq) {
                return (uint32_t)found - FIELD(uint32_t, self, 4);
            }
            count = (uint32_t)p - (uint32_t)found + count - 1;
            p = found + 1;
        }
    }
    return GAME_VAR(uint32_t, String_NoPosition);
}
