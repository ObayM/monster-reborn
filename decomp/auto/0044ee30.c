#include "../types/std.h"

/* Unshares the text and marks it as not to be shared. */
GAME_FN(0x44ee30, THISCALL, void, String_Freeze, (String *self)) {
    uint8_t *text = self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t len = self->length;
        if (len > 0xfffffffdu) {
            CALL(String_ThrowLengthError);
        }
        text = self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
            if (len == 0) {
                text[-1]--;
                self->text = NULL;
                self->length = 0;
                self->room = 0;
            } else {
                CALL(String_Grow, self, len);
            }
        } else if (len == 0) {
            if (text != NULL) {
                CALL(String_SetLength, self, 0);
            }
        } else if (self->room < len) {
            CALL(String_Grow, self, len);
        }
    }
    text = self->text;
    if (text != NULL) {
        text[-1] = 0xff;
    }
}
