#include "../types/std.h"

/* std::string-style append(src, n) on a ref-counted string */
GAME_FN(0x4028a0, THISCALL, uint32_t, String_AppendN, (String *self, uint8_t *src, uint32_t n)) {
    if (!(String_NoPosition - self->length > n))
        CALL(String_ThrowLengthError);
    if (n == 0)
        return (uint32_t)(uintptr_t)self;

    uint32_t newlen = n + self->length;
    if (newlen > 0xfffffffd)
        CALL(String_ThrowLengthError);

    uint8_t *text = self->text;
    uint8_t users;
    if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
        if (newlen == 0) {
            if (text == NULL)
                return (uint32_t)(uintptr_t)self;
            CALL(String_SetLength, self, 0);
            return (uint32_t)(uintptr_t)self;
        }
        if (self->room < newlen)
            CALL(String_Grow, self, newlen);
    } else {
        if (newlen == 0) {
            text[-1] = (uint8_t)(users - 1);
            String_Reset(self);
            return (uint32_t)(uintptr_t)self;
        }
        CALL(String_Grow, self, newlen);
    }

    uint8_t *dst = self->text + self->length;
    for (uint32_t i = n >> 2; i != 0; i--) {
        *(uint32_t *)dst = *(uint32_t *)src;
        src += 4;
        dst += 4;
    }
    for (uint32_t i = n & 3; i != 0; i--)
        *dst++ = *src++;
    text = self->text;
    self->length = newlen;
    text[newlen] = 0;
    return (uint32_t)(uintptr_t)self;
}
