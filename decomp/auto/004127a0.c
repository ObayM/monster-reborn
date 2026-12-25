#include "../types/std.h"

/* std::string::find(const char *s, size_type pos, size_type n) */
GAME_FN(0x4127a0, THISCALL, uint32_t, String_Find, (String *self, const char *s, uint32_t pos, uint32_t n)) {
    if (n == 0 && pos <= self->length) {
        return pos;
    }
    uint32_t len = self->length;
    if (pos < len && n <= len - pos) {
        uint32_t count = (len - pos) + (1 - n);
        const char *p = self->text + pos;
        for (;;) {
            const char *found = (const char *)CALL(Mem_FindByte, p, (int32_t)(int8_t)*s, count);
            if (found == NULL) {
                break;
            }
            int eq = 1;
            for (uint32_t i = 0; i < n; i++) {
                if (found[i] != s[i]) {
                    eq = 0;
                    break;
                }
            }
            if (eq) {
                return (uint32_t)found - (uint32_t)self->text;
            }
            count = (uint32_t)p - (uint32_t)found + count - 1;
            p = found + 1;
        }
    }
    return String_NoPosition;
}
