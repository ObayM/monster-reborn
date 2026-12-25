#include "../types/std.h"

/* returns where character i of the string lives, detaching it from other users first */
static uint32_t String_GetElemPtr_47a060(String *s, uint32_t i, uint32_t len) {
    if (len < i || s->text == NULL) {
        return ADDR(String_Empty);
    }

    uint8_t users = ((uint8_t *)s->text)[-1];
    if (users != 0 && users != 0xff) {
        uint32_t max_size = CALL_THIS(AT_String_MaxSize, s);
        if (max_size < len) {
            CALL(String_ThrowLengthError);
        }

        char *text = s->text;
        if (text != NULL) {
            uint8_t ref = ((uint8_t *)text)[-1];
            if (ref != 0 && ref != 0xff) {
                if (len == 0) {
                    ((uint8_t *)text)[-1] = (uint8_t)(ref - 1);
                    CALL(String_Tidy, s, 0);
                } else {
                    CALL(String_Grow, s, len);
                }
            } else {
                if (len == 0) {
                    CALL(String_SetLength, s, 0);
                } else if (s->room < len) {
                    CALL(String_Grow, s, len);
                }
            }
        } else {
            if (len != 0 && s->room < len) {
                CALL(String_Grow, s, len);
            }
        }
    }

    if (s->text != NULL) {
        ((uint8_t *)s->text)[-1] = 0xff;
    }
    return (uint32_t)s->text + i;
}

/* maps bytes 0xC0-0xFF in the string through a 64-entry table, so accented letters become plain ones */
GAME_FN(0x47a060, CDECLCALL, uint32_t, String_StripAccents, (String *self)) {
    uint16_t table[64] = {
        0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x43,
        0x45, 0x45, 0x45, 0x45, 0x49, 0x49, 0x49, 0x49,
        0x44, 0x4e, 0x4f, 0x4f, 0x4f, 0x4f, 0x4f, 0x00,
        0x00, 0x55, 0x55, 0x55, 0x55, 0x59, 0x50, 0x53,
        0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x63,
        0x65, 0x65, 0x65, 0x65, 0x69, 0x69, 0x69, 0x69,
        0x64, 0x6e, 0x6f, 0x6f, 0x6f, 0x6f, 0x6f, 0x00,
        0x00, 0x75, 0x75, 0x75, 0x75, 0x79, 0x70, 0x79
    };

    uint32_t result = 0x79;
    uint32_t len = self->length;
    if ((int32_t)len <= 0) {
        return result;
    }

    uint32_t i = 0;
    do {
        uint8_t *place = (uint8_t *)String_GetElemPtr_47a060(self, i, len);
        uint8_t c = *place;
        result = ((uint32_t)place & 0xffffff00u) | (uint32_t)c;

        if (c >= 0xc0) {
            len = self->length;
            uint8_t *mapped = (uint8_t *)String_GetElemPtr_47a060(self, i, len);
            *mapped = (uint8_t)table[c - 0xc0];
            result = (uint32_t)mapped;
        }

        len = self->length;
        i++;
    } while ((int32_t)len > (int32_t)i);

    return result;
}
