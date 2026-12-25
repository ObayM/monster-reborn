#include "../types/std.h"

/* std::string-style substr(dest, pos, n): builds the substring into dest, sharing the buffer when it spans the whole string */
GAME_FN(0x421d20, THISCALL, uint32_t, String_Substr, (String *self, String *dest, uint32_t pos, uint32_t n)) {
    dest->alloc = (uint8_t)(uint32_t)dest;
    String_Reset(dest);
    if (self->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t count = self->length - pos;
    if (n < count) count = n;

    if (dest == self) {
        uint32_t keep = String_NoPosition;
        count += pos;
        if (dest->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, dest);
        uint32_t tail = dest->length - count;
        if (tail < keep) keep = tail;
        if (keep != 0) {
            uint8_t *text = dest->text;
            CALL(Mem_MoveBytes, text + count, text + count + keep, tail - keep);
            uint32_t newLen = dest->length - keep;
            if (CALL(String_Reserve, dest, newLen, 0) & 0xff) {
                CALL(String_SetLength, dest, newLen);
            }
        }
        CALL(Str_Unshare, dest);
        uint32_t head = dest->length;
        count = pos < head ? pos : head;
        if (count != 0) {
            uint8_t *text = dest->text;
            CALL(Mem_MoveBytes, text, text + count, head - count);
            uint32_t newLen = dest->length - count;
            if (CALL(String_Reserve, dest, newLen, 0) & 0xff) {
                CALL(String_SetLength, dest, newLen);
            }
        }
        return (uint32_t)dest;
    }

    if (count != 0 && count == self->length) {
        uint8_t *text = (uint8_t *)String_Text(self);
        if (text[-1] < 0xfe) {
            CALL(String_Tidy, dest, 1);
            text = (uint8_t *)String_Text(self);
            dest->text = text;
            dest->length = self->length;
            dest->room = self->room;
            text[-1]++;
            return (uint32_t)dest;
        }
    }
    if (CALL(String_Reserve, dest, count, 1) & 0xff) {
        const uint8_t *src = (uint8_t *)String_Text(self) + pos;
        uint8_t *out = dest->text;
        for (uint32_t i = 0; i < count; i++) out[i] = src[i];
        dest->length = count;
        dest->text[count] = 0;
    }
    return (uint32_t)dest;
}
