#include "../decomp.h"

/* allocates a padded wide-char buffer, copies the existing string into it, releases the old buffer and adopts the new one */
typedef struct WideStr54d270 WideStr54d270;
struct WideStr54d270 {
    uint32_t reserved; /* 0x00 */
    uint16_t *data;    /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(WideStr54d270, data) == 4 && offsetof(WideStr54d270, len) == 8 &&
               offsetof(WideStr54d270, cap) == 0xc, "WideStr54d270");

GAME_FN(0x54d270, THISCALL, uint32_t, WideStr_Alloc_54d270, (WideStr54d270 *self, uint32_t size)) {
    uint32_t rounded = size | 0x1f;
    if (rounded > 0x7ffffffdu) {
        rounded = size;
    }
    uint32_t count = rounded + 2;
    if ((int32_t)count < 0) {
        count = 0;
    }
    uint32_t buf = CALL_CDECL(0x54a1d0, count * 2);

    uint32_t oldlen = self->len;
    uint32_t n = oldlen;
    if (n != 0) {
        if (n > rounded) {
            n = rounded;
        }
        uint32_t dst = buf + 2;
        uint16_t *src = self->data;
        if (n != 0) {
            do {
                uint16_t w = *src++;
                *(uint16_t *)(uintptr_t)dst = w;
                dst += 2;
                n--;
            } while (n != 0);
        }
    }

    uint32_t oldptr = (uint32_t)(uintptr_t)self->data;
    if (oldptr != 0) {
        uint8_t ref = *(uint8_t *)(uintptr_t)(oldptr - 1);
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, oldptr - 2);
        } else {
            *(uint8_t *)(uintptr_t)(oldptr - 1) = (uint8_t)(ref - 1);
        }
    }

    self->len = 0;
    uint32_t newptr = buf + 2;
    self->data = (uint16_t *)(uintptr_t)newptr;
    *(uint8_t *)(uintptr_t)(newptr - 1) = 0;
    self->cap = rounded;

    uint32_t newlen = oldlen > rounded ? rounded : oldlen;
    self->len = newlen;
    self->data[newlen] = 0;
    return newptr;
}
