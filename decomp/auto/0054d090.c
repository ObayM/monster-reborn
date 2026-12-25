#include "../decomp.h"

/* the string object's copy-on-write buffer is detached into a freshly owned copy of itself */
typedef struct WideStr WideStr;
struct WideStr {
    uint32_t field0;    /* 0x00 */
    uint16_t *buf;      /* 0x04  refcounted wide buffer; refcount byte at (uint8_t*)buf - 1 */
    uint32_t len;       /* 0x08  length in 16-bit units */
    uint32_t cap;       /* 0x0c  capacity in 16-bit units */
};
_Static_assert(offsetof(WideStr, buf) == 4 && offsetof(WideStr, len) == 8 && offsetof(WideStr, cap) == 0xc, "WideStr");

GAME_FN(0x54d090, THISCALL, void, WideString_Unshare, (WideStr *self)) {
    uint16_t *src = self->buf;
    uint32_t length;
    uint16_t *cur;
    uint8_t ref;

    if (src == NULL) return;
    ref = ((uint8_t *)src)[-1];
    if (ref == 0 || ref == 0xff) return;

    ((uint8_t *)src)[-1] = (uint8_t)(ref - 1);
    self->buf = NULL;
    self->len = 0;
    self->cap = 0;

    length = CALL(WideStr_Len, (uint32_t)(uintptr_t)src);
    if (length > 0x7ffffffdu) {
        CALL(String_ThrowLengthError);
    }

    /* self->buf is read again here, after the calls above may have changed it */
    cur = self->buf;
    if (cur != NULL) {
        uint8_t cur_ref = ((uint8_t *)cur)[-1];
        if (cur_ref != 0 && cur_ref != 0xff) {
            if (length != 0) {
                CALL(WideString_Grow, self, length);
                goto copy;
            }
            ((uint8_t *)cur)[-1] = (uint8_t)(cur_ref - 1);
            CALL(WideString_Tidy, self, 0);
            return;
        }
    }
    if (length == 0) {
        CALL(WideString_Tidy, self, 1);
        return;
    }
    if (self->cap > 0x1fu || self->cap < length) {
        CALL(WideString_Tidy, self, 1);
        CALL(WideString_Grow, self, length);
    }
copy:
    {
        uint16_t *dst = self->buf;
        uint16_t *from = src;
        uint32_t left = length;
        while (left != 0) {
            *dst++ = *from++;
            left--;
        }
        dst = self->buf;
        self->len = length;
        dst[length] = 0;
    }
}
