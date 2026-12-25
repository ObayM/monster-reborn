#include "../decomp.h"

/* CRT tolower for one char or DBCS char, locale-aware */
GAME_FN(0x5c4202, CDECLCALL, int32_t, Crt_ToLowerLocale, (int32_t c)) {
    uint8_t text[4];
    uint8_t lowered[4];
    uint32_t type;
    int32_t length;

    *(int32_t *)text = c;
    *(int32_t *)lowered = 0;

    if (Locale_CtypeId == 0) {
        if (c >= 'A' && c <= 'Z') {
            c += 0x20;
        }
        return c;
    }

    if (c < 0x100) {
        if (Locale_MaxCharBytes > 1) {
            type = CALL(Char_GetTypeMask, c, 1);
        } else {
            type = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & 1;
        }
        if (type == 0) {
            return c;
        }
    }

    if (GAME_VAR(uint8_t *, ADDR(Ctype_Table))[((uint32_t)(c >> 8) & 0xff) * 2 + 1] & 0x80) {
        text[2] = 0;
        text[0] = (uint8_t)(c >> 8);
        text[1] = (uint8_t)c;
        length = 2;
    } else {
        text[1] = 0;
        text[0] = (uint8_t)c;
        length = 1;
    }

    type = CALL(Crt_MapLocaleString, Locale_CtypeId, 0x100, text, length, lowered, 3, 0, 1);
    if (type == 0) {
        return c;
    }
    if (type == 1) {
        return (int32_t)lowered[0];
    }
    return (int32_t)(((uint32_t)lowered[1] << 8) | lowered[0]);
}
