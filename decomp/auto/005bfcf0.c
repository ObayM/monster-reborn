#include "../types/std.h"

/* forward copy matching rep movsd followed by rep movsb */
static void copy_forward(uint8_t *dst, const uint8_t *src, uint32_t count) {
    volatile const uint8_t *s = src;
    volatile uint8_t *d = dst;
    uint32_t words = count >> 2;

    while (words != 0) {
        uint32_t v = (uint32_t)s[0]
                   | ((uint32_t)s[1] << 8)
                   | ((uint32_t)s[2] << 16)
                   | ((uint32_t)s[3] << 24);
        d[0] = (uint8_t)v;
        d[1] = (uint8_t)(v >> 8);
        d[2] = (uint8_t)(v >> 16);
        d[3] = (uint8_t)(v >> 24);
        s += 4;
        d += 4;
        words--;
    }

    uint32_t bytes = count & 3;
    while (bytes != 0) {
        *d = *s;
        s++;
        d++;
        bytes--;
    }
}

static uint32_t text_length(const uint8_t *text) {
    volatile const uint8_t *p = text;
    uint32_t n = 0;
    while (p[n] != 0)
        n++;
    return n;
}

/* std::string::replace: erases erase_count characters at pos and inserts insert_count bytes from src */
GAME_FN(0x5bfcf0, THISCALL, uint32_t, String_Replace,
        (String *self, uint32_t pos, uint32_t erase_count, const uint8_t *src, uint32_t insert_count)) {
    if (self->length < pos)
        CALL(String_ThrowOutOfRange);

    uint32_t cur_length = self->length;
    uint32_t removable = cur_length - pos;
    if (removable < erase_count) {
        erase_count = removable;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = erase_count;
    }

    if (String_NoPosition - insert_count <= cur_length - erase_count)
        CALL(String_ThrowLengthError);

    /* the buffer is shared with other strings: make a private copy of the old text first */
    uint8_t *old_text = (uint8_t *)self->text;
    if (old_text != NULL && old_text[-1] != 0 && old_text[-1] != 0xFF) {
        CALL(String_Tidy, self, 1);
        uint32_t old_length = text_length(old_text);
        if ((CALL(String_Reserve, self, old_length, 1) & 0xFF) != 0) {
            if (old_length != 0)
                copy_forward((uint8_t *)self->text, old_text, old_length);
            uint8_t *new_text = (uint8_t *)self->text;
            self->length = old_length;
            new_text[old_length] = 0;
        }
    }

    uint32_t tail_length = self->length - pos - erase_count;
    if (insert_count < erase_count) {
        uint8_t *base = (uint8_t *)self->text + pos;
        CALL(Mem_MoveBytes, base + insert_count, base + erase_count, tail_length);
    }

    if (insert_count == 0 && erase_count == 0)
        return (uint32_t)self;

    uint32_t new_length = (insert_count - erase_count) + self->length;
    if (new_length > 0xFFFFFFFD)
        CALL(String_ThrowLengthError);

    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xFF) {
        if (new_length == 0) {
            text[-1]--;
            CALL(String_Tidy, self, 0);
            return (uint32_t)self;
        }
        CALL(String_Grow, self, new_length);
    } else {
        if (new_length == 0) {
            if (text == NULL)
                return (uint32_t)self;
            self->length = 0;
            *text = 0;
            return (uint32_t)self;
        }
        if (self->room < new_length)
            CALL(String_Grow, self, new_length);
    }

    if (erase_count < insert_count) {
        uint8_t *base = (uint8_t *)self->text + pos;
        CALL(Mem_MoveBytes, base + insert_count, base + erase_count, tail_length);
    }

    if (insert_count != 0)
        copy_forward((uint8_t *)self->text + pos, src, insert_count);

    uint8_t *final_text = (uint8_t *)self->text;
    self->length = new_length;
    final_text[new_length] = 0;

    return (uint32_t)self;
}
