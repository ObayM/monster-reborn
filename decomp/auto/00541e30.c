#include "../types/std.h"

/* In-place MBCS-aware lowercase of a ref-counted string object (copy-on-write first) */
GAME_FN(0x541e30, CDECLCALL, void, String_MakeLower, (String *self)) {
    /* if the text is still shared with another string, get a copy of our own first */
    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t length = self->length;
        if (length > 0xfffffffd) {
            CALL(String_ThrowLengthError);
        }
        uint8_t *reloaded = (uint8_t *)self->text;
        if (reloaded != NULL && reloaded[-1] != 0 && reloaded[-1] != 0xff) {
            if (length == 0) {
                reloaded[-1]--;
                CALL(String_Tidy, self, length);
                goto frozen;
            }
            CALL(String_Grow, self, length);
        } else {
            if (length == 0) {
                if (reloaded != NULL) {
                    CALL(String_SetLength, self, length);
                }
            } else if (self->room < length) {
                CALL(String_Grow, self, length);
            }
        }
    }
frozen:
    /* from here on the text is ours alone */
    text = (uint8_t *)self->text;
    if (text != NULL) {
        text[-1] = 0xff;
    }
    uint8_t *pos = (uint8_t *)self->text;
    uint8_t lead = 0;   /* set after a lead byte, so its trail byte is left alone */
    for (;;) {
        text = (uint8_t *)self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Reserve, self, self->length, 0);
        }
        text = (uint8_t *)self->text;
        if (text != NULL) {
            text[-1] = 0xff;
        }
        text = (uint8_t *)self->text;
        uint8_t *end;
        if (text == NULL) {
            end = NULL;
        } else {
            end = text + self->length;
        }
        if (pos == end) break;
        if (lead) {
            lead = 0;
            pos++;
        } else {
            uint8_t c = *pos;
            if (Codepage_LeadByteFlags[c] & 4) {
                lead = 1;
                pos++;
            } else {
                lead = 0;
                *pos = (uint8_t)CALL(Crt_ToLower, (uint32_t)(int32_t)(int8_t)c);
                pos++;
            }
        }
    }
}
