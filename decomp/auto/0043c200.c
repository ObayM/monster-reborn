#include "../types/std.h"

/* std::string::append(count, ch): appends count copies of ch, unsharing copy-on-write buffers as needed */
GAME_FN(0x43c200, THISCALL, String *, String_AppendFill, (String *self, uint32_t count, uint32_t ch)) {
    if (String_NoPosition - self->length <= count)
        CALL(String_ThrowLengthError);
    if (count == 0)
        return self;
    uint32_t new_length = self->length + count;
    if (new_length > 0xfffffffdu)
        CALL(String_ThrowLengthError);

    int unshared = 1;
    if (self->text != NULL) {
        uint8_t users = self->text[-1];
        if (users != 0 && users != 0xff) {
            if (new_length == 0) {
                self->text[-1] = (uint8_t)(users - 1);
                self->text = NULL;
                self->length = 0;
                self->room = 0;
                return self;
            }
            CALL(String_Grow, self, new_length);
            unshared = 0;
        }
    }
    if (unshared) {
        if (new_length == 0) {
            if (self->text == NULL)
                return self;
            CALL(String_SetLength, self, 0);
            return self;
        }
        if (self->room < new_length)
            CALL(String_Grow, self, new_length);
    }

    char fill = (char)ch;
    char *dst = self->text + self->length;
    for (uint32_t i = 0; i < count; i++)
        dst[i] = fill;
    char *text = self->text;
    self->length = new_length;
    text[new_length] = 0;
    return self;
}
