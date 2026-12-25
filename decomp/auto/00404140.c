#include "../decomp.h"

/* std::string::append(const string &str, size_t pos, size_t n) (MSVC 6 refcounted basic_string) */
GAME_FN(0x404140, THISCALL, uint32_t, String_AppendSub, (uint8_t *self, uint8_t *str, uint32_t pos, uint32_t n)) {
    uint32_t rem, newlen, i, cnt;
    uint8_t *p, *src, *dst;

    if (FIELD(uint32_t, str, 8) < pos) {
        CALL(String_ThrowOutOfRange);
    }
    rem = FIELD(uint32_t, str, 8) - pos;
    if (rem < n) n = rem;
    if (String_NoPosition - FIELD(uint32_t, self, 8) <= n) {
        CALL(String_ThrowLengthError);
    }
    if (n == 0) return (uint32_t)self;
    newlen = FIELD(uint32_t, self, 8) + n;
    if (newlen > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    p = FIELD(uint8_t *, self, 4);
    if (p == 0 || p[-1] == 0 || p[-1] == 0xff) {
        if (newlen == 0) {
            if (p == 0) return (uint32_t)self;
            FIELD(uint32_t, self, 8) = 0;
            *p = 0;
            return (uint32_t)self;
        }
        if (FIELD(uint32_t, self, 0xc) < newlen) {
            CALL(String_Grow, self, newlen);
        }
    } else {
        if (newlen == 0) {
            p[-1] = (uint8_t)(p[-1] - 1);
            CALL(String_Tidy, self, 0);
            return (uint32_t)self;
        }
        CALL(String_Grow, self, newlen);
    }
    src = FIELD(uint8_t *, str, 4);
    if (src == 0) src = (uint8_t *)ADDR(String_Empty);
    src += pos;
    dst = FIELD(uint8_t *, self, 4) + FIELD(uint32_t, self, 8);
    cnt = n >> 2;
    for (i = 0; i < cnt; i++) {
        FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
        dst += 4;
        src += 4;
    }
    cnt = n & 3;
    for (i = 0; i < cnt; i++) {
        *dst++ = *src++;
    }
    p = FIELD(uint8_t *, self, 4);
    FIELD(uint32_t, self, 8) = newlen;
    p[newlen] = 0;
    return (uint32_t)self;
}
