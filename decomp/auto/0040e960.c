#include "../types/std.h"

/* basic_string-style constructor: copies a C string into the string object, taking the allocator byte from the second argument */
GAME_FN(0x40e960, THISCALL, uint8_t *, String_Construct, (String *self, const char *src, uint8_t *alloc)) {
    uint32_t len;
    const char *scan;
    uint32_t room;
    uint8_t *dst;
    uint32_t i;
    uint32_t users;

    self->alloc = *alloc;
    String_Reset(self);

    scan = src;
    len = 0;
    while (*scan++ != 0) len++;
    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    {
        uint8_t *text = (uint8_t *)self->text;
        int needAlloc = 0;
        if (text == NULL || (users = text[-1]) == 0 || users == 0xff) {
            /* not holding a shared buffer: keep it only if it is small and long enough */
            if (len == 0) {
                CALL(String_Tidy, self, 1);
                return (uint8_t *)self;
            }
            room = self->room;
            if (!(room <= 0x1f && room >= len)) {
                CALL(String_Tidy, self, 1);
                needAlloc = 1;
            }
        } else {
            if (len == 0) {
                text[-1] = (uint8_t)(users - 1);
                CALL(String_Tidy, self, 0);
                return (uint8_t *)self;
            }
            needAlloc = 1;
        }
        if (needAlloc) {
            CALL(String_Grow, self, len);
        }
    }

    dst = (uint8_t *)self->text;
    for (i = 0; i < len; i++) {
        dst[i] = (uint8_t)src[i];
    }
    self->length = len;
    self->text[len] = 0;
    return (uint8_t *)self;
}
