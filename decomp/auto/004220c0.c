#include "../decomp.h"

/* std::string::rfind(const char *s, size_t pos, size_t n) */
GAME_FN(0x4220c0, THISCALL, uint32_t, String_RFind, (uint8_t *self, const uint8_t *s, uint32_t pos, uint32_t n)) {
    uint32_t size = FIELD(uint32_t, self, 8);
    uint8_t *base;
    uint8_t *p;
    if (n == 0) {
        if (pos >= size) return size;
        return pos;
    }
    if (n > size) return GAME_VAR(uint32_t, String_NoPosition);
    {
        uint32_t off = size - n;
        if (pos < off) off = pos;
        base = FIELD(uint8_t *, self, 4);
        p = base + off;
    }
    for (;;) {
        if (*p == s[0]) {
            uint32_t i = 0;
            while (i < n && p[i] == s[i]) i++;
            if (i == n) return (uint32_t)(p - base);
        }
        if (p == base) return GAME_VAR(uint32_t, String_NoPosition);
        p--;
    }
}
