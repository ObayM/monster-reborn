#include "../decomp.h"

/* assigns a counted UTF-16 string from a source buffer, replacing the buffer when it is shared */
typedef struct WideStr54d1c0 WideStr54d1c0;
struct WideStr54d1c0 {
    uint8_t alloc;      /* 0x00 */
    uint16_t *text;     /* 0x04  the byte in front of the text counts who else uses the buffer */
    uint32_t length;    /* 0x08 */
    uint32_t room;      /* 0x0c */
};
_Static_assert(offsetof(WideStr54d1c0, text) == 4 && offsetof(WideStr54d1c0, length) == 8 &&
               offsetof(WideStr54d1c0, room) == 0xc, "WideStr54d1c0");

GAME_FN(0x54d1c0, THISCALL, uint32_t, WideString_Assign, (WideStr54d1c0 *self, const uint16_t *src, uint32_t len)) {
    if (len > 0x7ffffffd) {
        CALL(String_ThrowLengthError);
    }
    if (self->text != NULL) {
        uint8_t users = ((uint8_t *)self->text)[-1];
        if (users != 0 && users != 0xff) {
            /* the buffer is shared with another string, so it has to be replaced */
            if (len == 0) {
                ((uint8_t *)self->text)[-1] = (uint8_t)(users - 1);
                self->text = NULL;
                self->length = 0;
                self->room = 0;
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
    if (!(self->room <= 0x1f && self->room >= len)) {
        CALL(WideString_Tidy, self, 1);
        CALL(WideString_Grow, self, len);
    }
Copy:
    {
        uint16_t *dst = self->text;
        uint32_t n = len;
        while (n != 0) {
            *dst = *src;
            src++;
            dst++;
            n--;
        }
        self->length = len;
        self->text[len] = 0;
    }
    return (uint32_t)self;
}
