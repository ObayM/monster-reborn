#include "../types/std.h"

/* copy-on-write string: detach from a shared buffer by making a private copy of the contents */
GAME_FN(0x404230, THISCALL, void, Str_Unshare, (String *self)) {
    uint8_t *src = (uint8_t *)self->text;
    if (src == 0) return;
    uint8_t refcount = src[-1];
    if (refcount == 0 || refcount == 0xff) return;
    src[-1] = refcount - 1;
    self->text = 0;
    self->length = 0;
    self->room = 0;

    uint32_t len = 0;
    uint8_t *p = src;
    while (*p++ != 0) len++;

    if (len > 0xfffffffdu) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *text = (uint8_t *)self->text;
    if (text == 0 || text[-1] == 0 || text[-1] == 0xff) {
        if (len == 0) {
            CALL(String_Tidy, self, 1);
            return;
        }
        if (self->room > 0x1f || self->room < len) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, len);
        }
    } else {
        if (len == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return;
        }
        CALL(String_Grow, self, len);
    }

    uint8_t *dst = (uint8_t *)self->text;
    for (uint32_t i = 0; i < len; i++) dst[i] = src[i];
    self->length = len;
    self->text[len] = 0;
}
