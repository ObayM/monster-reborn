#include "../types/std.h"

/* CString-style AllocBuffer: make room for len characters, letting go of the buffer when this string holds the only reference */
GAME_FN(0x402980, THISCALL, uint8_t, String_Reserve, (String *self, uint32_t len, uint32_t exact)) {
    uint8_t *text;
    uint8_t c;
    uint8_t flag = (uint8_t)exact;

    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    text = self->text;

    /* a buffer shared through a real reference count: copy it on write, or drop it */
    if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
        if (len != 0) {
            CALL(String_Grow, self, len);
            return 1;
        }
        text[-1] = (uint8_t)(text[-1] - 1);
        String_Reset(self);
        return 0;
    }

    if (len == 0) {
        if (flag == 0) {
            if (text != 0) {
                self->length = 0;
                *text = 0;
            }
            return 0;
        }
        if (text != 0) {
            c = text[-1];
            if (c != 0 && c != 0xff) {
                text[-1] = (uint8_t)(c - 1);
                String_Reset(self);
                return 0;
            }
            CALL(Mem_Free, text - 1);
        }
        String_Reset(self);
        return 0;
    }

    if (flag != 0) {
        uint32_t cap = self->room;
        if (cap <= 0x1f && cap >= len) {
            return 1;
        }
        if (text != 0) {
            c = text[-1];
            if (c != 0 && c != 0xff) {
                text[-1] = (uint8_t)(c - 1);
                String_Reset(self);
                CALL(String_Grow, self, len);
                return 1;
            }
            CALL(Mem_Free, text - 1);
        }
        String_Reset(self);
        CALL(String_Grow, self, len);
        return 1;
    }

    if (self->room >= len) {
        return 1;
    }
    CALL(String_Grow, self, len);
    return 1;
}
