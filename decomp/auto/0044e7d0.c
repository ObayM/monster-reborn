#include "../types/text_input.h"

/* Erases one character from the input text, then refreshes the box. */
static uint32_t str_len32(const uint8_t *p)
{
    uint32_t n = 0;
    while (p[n] != 0) {
        ++n;
    }
    return n;
}

GAME_FN(0x44e7d0, THISCALL, uint32_t, TextInput_EraseChar, (TextInput *self, uint32_t pos))
{
    int32_t length = (int32_t)self->text.length;
    if ((int32_t)pos >= length) {
        return (uint32_t)length;
    }

    String *text = &self->text;
    uint32_t count = 1;
    if (text->length < pos) {
        CALL(String_ThrowOutOfRange);
    }

    uint8_t *buffer = (uint8_t *)text->text;
    uint32_t zero = 0;
    if (buffer != NULL) {
        uint8_t users = buffer[-1];
        if (users != 0 && users != 0xff) {
            buffer[-1] = (uint8_t)(users - 1);
            text->text = NULL;
            text->length = 0;
            text->room = 0;
            uint32_t n = str_len32(buffer);
            CALL(String_AssignN, text, buffer, n);
            zero = 0;
        }
    }

    uint32_t old_length = text->length;
    uint32_t remaining = old_length - pos;
    if (remaining < 1) {
        count = remaining;
        if (count <= zero) {
            return CALL(TextInput_SetText, self, text);
        }
    }

    {
        uint8_t *p = (uint8_t *)text->text;
        uint32_t move_count = old_length - count - pos;
        CALL(Mem_MoveBytes, p + pos, p + count + pos, move_count);
    }

    uint32_t new_length = text->length - count;
    if (new_length > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *current = (uint8_t *)text->text;
    if (current != NULL) {
        uint8_t users = current[-1];
        if (users != 0 && users != 0xff) {
            if (new_length == 0) {
                current[-1] = (uint8_t)(users - 1);
                CALL(String_Tidy, text, 0);
                return CALL(TextInput_SetText, self, text);
            }
            CALL(String_Grow, text, new_length);
            goto set_length;
        }
    }

    if (new_length != 0) {
        if (text->room < new_length) {
            CALL(String_Grow, text, new_length);
        }
        goto set_length;
    }

    if (current == NULL) {
        return CALL(TextInput_SetText, self, text);
    }
    text->length = 0;
    current[0] = 0;
    return CALL(TextInput_SetText, self, text);

set_length:
    {
        uint8_t *p = (uint8_t *)text->text;
        text->length = new_length;
        p[new_length] = 0;
    }
    return CALL(TextInput_SetText, self, text);
}
