#include "../types/std.h"

/* Scans the character string on the object and returns whether any token matches the supplied value. */
GAME_FN(0x563c60, THISCALL, uint32_t, String_ContainsToken, (void *self, uint32_t token)) {
    String *str = &FIELD(String, self, 0x364);
    uint32_t code = str->length;

    if (code != 0) {
        const char *text = String_Text(str);

        code = (code & 0xffffff00u) | (uint8_t)*text;
        if ((uint8_t)code != 0) {
            for (;;) {
                code &= 0xffu;
                text++;
                /* a lead byte means the character has a second byte */
                if ((((const uint8_t *)0xa59841u)[code] & 4u) != 0) {
                    code |= (uint32_t)(int32_t)(signed char)*text << 8;
                    text++;
                }

                if (code == token)
                    return (code & 0xffffff00u) | 1u;

                code = (code & 0xffffff00u) | (uint8_t)*text;
                if ((uint8_t)code == 0)
                    break;
            }
        }
    }

    return code & 0xffffff00u;
}
