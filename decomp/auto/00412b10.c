#include "../types/std.h"

/* std::string-style assign(const char *src, size_t n) on a ref-counted string */
GAME_FN(0x412b10, THISCALL, uint32_t, String_AssignN, (uint32_t self, const uint8_t *src, uint32_t n)) {
    String *s = (String *)(uintptr_t)self;
    uint8_t *text;
    uint8_t users;
    uint32_t *dst32;
    const uint32_t *src32;
    uint8_t *dst8;
    const uint8_t *src8;
    uint32_t words, rest;

    if (n > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = s->text;
    if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
        if (n == 0) {
            CALL(String_Tidy, self, 1);
            return self;
        }
        if (!(s->room <= 0x1f && n <= s->room)) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, n);
        }
    } else {
        if (n == 0) {
            text[-1] = (uint8_t)(users - 1);
            s->text = NULL;
            s->length = 0;
            s->room = 0;
            return self;
        }
        CALL(String_Grow, self, n);
    }
    dst32 = (uint32_t *)s->text;
    src32 = (const uint32_t *)src;
    for (words = n >> 2; words != 0; words--) {
        *dst32++ = *src32++;
    }
    dst8 = (uint8_t *)dst32;
    src8 = (const uint8_t *)src32;
    for (rest = n & 3; rest != 0; rest--) {
        *dst8++ = *src8++;
    }
    s->length = n;
    s->text[n] = 0;
    return self;
}
