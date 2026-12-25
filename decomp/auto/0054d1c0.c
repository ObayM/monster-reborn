#include "../decomp.h"

/* assigns a counted UTF-16 string from a source buffer, managing shared/copy-on-write storage */
typedef struct Str54 Str54;
struct Str54 {
    void *field0;   /* 0x00 */
    uint16_t *buf;  /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
};
_Static_assert(offsetof(Str54, buf) == 4 && offsetof(Str54, len) == 8 && offsetof(Str54, cap) == 0xc, "Str54");

GAME_FN(0x54d1c0, THISCALL, uint32_t, WideString_Assign, (Str54 *self, const uint16_t *src, uint32_t len)) {
    if (len > 0x7ffffffd) {
        CALL(String_ThrowLengthError);
    }
    if (self->buf != NULL) {
        uint8_t ref = ((uint8_t *)self->buf)[-1];
        if (ref != 0 && ref != 0xff) {
            if (len == 0) {
                ((uint8_t *)self->buf)[-1] = (uint8_t)(ref - 1);
                self->buf = NULL;
                self->len = 0;
                self->cap = 0;
                return (uint32_t)self;
            }
            CALL(WideString_Grow, self, len);
            goto Copy;
        }
    }
    if (len == 0) {
        CALL(WideString_Tidy, self, 1);
        return (uint32_t)self;
    }
    if (!(self->cap <= 0x1f && self->cap >= len)) {
        CALL(WideString_Tidy, self, 1);
        CALL(WideString_Grow, self, len);
    }
Copy:
    {
        uint16_t *dst = self->buf;
        uint32_t n = len;
        while (n != 0) {
            *dst = *src;
            src++;
            dst++;
            n--;
        }
        self->len = len;
        self->buf[len] = 0;
    }
    return (uint32_t)self;
}
