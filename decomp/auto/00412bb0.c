#include "../types/std.h"

/* string erase(pos, n): removes n chars at pos, copy-on-write aware; returns this */
GAME_FN(0x412bb0, THISCALL, uint32_t, String_Erase, (uint32_t self, uint32_t pos, uint32_t n)) {
    String *s = (String *)(uintptr_t)self;
    char *text;
    uint32_t len, rem;

    if (s->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    text = s->text;
    if (text != NULL && text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        uint32_t i;
        text[-1] = text[-1] - 1;
        s->text = NULL;
        s->length = 0;
        s->room = 0;
        len = 0;
        while (text[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, self, len, 1) != 0) {
            char *dst = s->text;
            for (i = 0; i < len; i++) dst[i] = text[i];
            CALL(String_SetLength, self, len);
        }
    }
    rem = s->length - pos;
    if (rem < n) n = rem;
    if (n == 0) return self;

    char *at = s->text + pos;
    CALL(Mem_MoveBytes, at, at + n, rem - n);
    rem = s->length - n;
    if (rem > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = s->text;
    if (text != NULL && text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        if (rem == 0) {
            text[-1] = text[-1] - 1;
            CALL(String_Tidy, self, 0);
            return self;
        }
        CALL(String_Grow, self, rem);
    } else {
        if (rem == 0) {
            if (text == NULL) return self;
            s->length = 0;
            text[0] = 0;
            return self;
        }
        if (s->room < rem) {
            CALL(String_Grow, self, rem);
        }
    }
    s->length = rem;
    s->text[rem] = 0;
    return self;
}
