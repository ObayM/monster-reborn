#include "../types/std.h"

/* assigns a refcounted string buffer to *this, sharing the source buffer when possible */
GAME_FN(0x40fef0, THISCALL, void, String_AssignValue, (String *self, uint32_t result, uint8_t *src, uint32_t len, uint32_t extra)) {
    uint32_t no_position = String_NoPosition;
    uint32_t count = len;
    (void)result;

    if (no_position < count) count = no_position;

    if ((uint8_t *)self == (uint8_t *)guest_frame() + 0x20) {
        if (self->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        uint32_t tail = self->length - count;
        uint32_t keep = no_position;
        if (tail < keep) keep = tail;
        if (keep != 0) {
            uint8_t *base = self->text + count;
            CALL(Mem_MoveBytes, base, base + keep, tail - keep);
            uint32_t new_length = self->length - keep;
            if ((uint8_t)CALL(String_Reserve, self, new_length, 0) != 0) {
                CALL(String_SetLength, self, new_length);
            }
        }
        CALL(String_Erase, self, 0, 0);
    } else {
        int do_copy = 1;
        if (count != 0 && count == len) {
            uint8_t *text = src ? src : (uint8_t *)ADDR(String_Empty);
            if (text[-1] < 0xfe) {
                CALL(String_Tidy, self, 1);
                text = src ? src : (uint8_t *)ADDR(String_Empty);
                self->text = text;
                self->length = len;
                self->room = extra;
                text[-1]++;
                do_copy = 0;
            }
        }
        if (do_copy) {
            if ((uint8_t)CALL(String_Reserve, self, count, 1) != 0) {
                uint8_t *from = src ? src : (uint8_t *)ADDR(String_Empty);
                uint8_t *to = self->text;
                uint32_t i;
                for (i = count >> 2; i != 0; i--) {
                    *(uint32_t *)to = *(uint32_t *)from;
                    from += 4;
                    to += 4;
                }
                for (i = count & 3; i != 0; i--) *to++ = *from++;
                CALL(String_SetLength, self, count);
            }
        }
    }

    if (src != 0) {
        uint8_t users = src[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(src - 1));
        } else {
            src[-1] = (uint8_t)(users - 1);
        }
    }
}
