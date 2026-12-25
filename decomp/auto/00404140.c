#include "../types/std.h"

/* std::string::append(const string &str, size_t pos, size_t n) (MSVC 6 refcounted basic_string) */
GAME_FN(0x404140, THISCALL, uint32_t, String_AppendSub, (String *self, String *str, uint32_t pos, uint32_t n)) {
    if (str->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t rem = str->length - pos;
    if (rem < n) n = rem;
    if (String_NoPosition - self->length <= n) {
        CALL(String_ThrowLengthError);
    }
    if (n == 0) return (uint32_t)self;
    uint32_t newlen = self->length + n;
    if (newlen > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    uint8_t *text = (uint8_t *)self->text;
    if (text == 0 || text[-1] == 0 || text[-1] == 0xff) {
        if (newlen == 0) {
            if (text == 0) return (uint32_t)self;
            self->length = 0;
            *text = 0;
            return (uint32_t)self;
        }
        if (self->room < newlen) {
            CALL(String_Grow, self, newlen);
        }
    } else {
        if (newlen == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return (uint32_t)self;
        }
        CALL(String_Grow, self, newlen);
    }
    const uint8_t *src = (const uint8_t *)String_Text(str) + pos;
    uint8_t *dst = (uint8_t *)self->text + self->length;
    uint32_t count = n >> 2;
    for (uint32_t i = 0; i < count; i++) {
        *(uint32_t *)dst = *(const uint32_t *)src;
        dst += 4;
        src += 4;
    }
    count = n & 3;
    for (uint32_t i = 0; i < count; i++) {
        *dst++ = *src++;
    }
    self->length = newlen;
    self->text[newlen] = 0;
    return (uint32_t)self;
}
