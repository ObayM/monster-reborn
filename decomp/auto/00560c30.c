#include "../types/std.h"

/* builds a string that is the given character followed by the text of src */
GAME_FN(0x560c30, CDECLCALL, String *, String_Prepend, (String *out, uint32_t ch, String *src)) {
    String copy;
    copy.alloc = (uint8_t)ch;
    copy.text = NULL;
    copy.length = 0;
    copy.room = 0;
    CALL(String_AssignFill, &copy, 1, ch);

    uint32_t count = 0xffffffff;
    if (src->length < 0xffffffffu) {
        count = src->length;
    }
    if (0xffffffffu - copy.length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        uint32_t newLen = copy.length + count;
        if ((uint8_t)CALL(String_Reserve, &copy, newLen, 0) != 0) {
            const uint8_t *from = (const uint8_t *)String_Text(src);
            uint8_t *to = copy.text + copy.length;
            uint32_t i;
            for (i = count >> 2; i != 0; i--) {
                *(uint32_t *)to = *(const uint32_t *)from;
                from += 4;
                to += 4;
            }
            for (i = count & 3; i != 0; i--) {
                *to++ = *from++;
            }
            copy.length = newLen;
            copy.text[newLen] = 0;
        }
    }

    out->alloc = copy.alloc;
    out->text = NULL;
    out->length = 0;
    out->room = 0;
    CALL(String_AssignSub, out, &copy, 0, String_NoPosition);
    if (copy.text != NULL) {
        uint8_t users = copy.text[-1];
        if (users != 0 && users != 0xff) {
            copy.text[-1] = (uint8_t)(users - 1);
            return out;
        }
        CALL(Mem_Free, copy.text - 1);
    }
    return out;
}
