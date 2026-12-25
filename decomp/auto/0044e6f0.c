#include "../types/text_input.h"

/* Inserts one character at pos into the input text, then refreshes the box and moves the cursor on. */
GAME_FN(0x44e6f0, THISCALL, void, TextInput_InsertChar, (TextInput *self, uint32_t ch, int32_t pos))
{
    uint32_t length;
    uint32_t new_length;
    uint8_t *buf;

    if (pos < 0) {
        pos = (int32_t)self->text.length;
    }
    if (pos > (int32_t)self->text.length) {
        return;
    }
    if (self->text.length < (uint32_t)pos) {
        CALL(String_ThrowOutOfRange);
    }

    length = self->text.length;
    if ((uint32_t)(String_NoPosition - length) <= 1u) {
        CALL(String_ThrowLengthError);
    }

    new_length = self->text.length + 1;
    if (new_length > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    buf = (uint8_t *)self->text.text;
    if (buf != NULL && buf[-1] != 0 && buf[-1] != 0xff) {
        /* The refcount byte in front of a shared buffer makes this string copy-on-write. */
        if (new_length == 0) {
            uint8_t refs = buf[-1];
            buf[-1] = (uint8_t)(refs - 1);
            CALL(String_Tidy, &self->text, new_length);
            goto done;
        }
        CALL(String_Grow, &self->text, new_length);
    } else {
        if (new_length == 0) {
            if (buf != NULL) {
                self->text.length = 0;
                buf[0] = 0;
            }
            goto done;
        }
        if (self->text.room < new_length) {
            CALL(String_Grow, &self->text, new_length);
        }
    }

    {
        uint8_t *dest = (uint8_t *)self->text.text;
        uint32_t old_length = self->text.length;
        uint32_t index = (uint32_t)pos;
        CALL(Mem_MoveBytes, dest + index + 1, dest + index, old_length - index);
    }
    {
        uint8_t *dest = (uint8_t *)self->text.text;
        dest[(uint32_t)pos] = (uint8_t)ch;
        self->text.length = new_length;
        dest[new_length] = 0;
    }

done:
    CALL(TextInput_SetText, self, &self->text);
    self->cursor = self->cursor + 1;
}
