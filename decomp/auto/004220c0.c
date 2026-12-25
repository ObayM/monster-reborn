#include "../types/std.h"

/* std::string::rfind(const char *s, size_t pos, size_t n) */
GAME_FN(0x4220c0, THISCALL, uint32_t, String_RFind, (String *self, const char *s, uint32_t pos, uint32_t n)) {
    uint32_t size = self->length;
    if (n == 0) {
        if (pos >= size) return size;
        return pos;
    }
    if (n > size) return String_NoPosition;

    char *base = self->text;
    uint32_t start = size - n;
    if (pos < start) start = pos;
    for (char *p = base + start; ; p--) {
        if (*p == s[0]) {
            uint32_t i = 0;
            while (i < n && p[i] == s[i]) i++;
            if (i == n) return (uint32_t)(p - base);
        }
        if (p == base) return String_NoPosition;
    }
}
