#include "../decomp.h"

/* CRT tolower for a single char/DBCS char, locale-aware */
GAME_FN(0x5c4202, CDECLCALL, int32_t, Crt_ToLowerLocale, (int32_t c)) {
    uint8_t buf[4];
    uint8_t out[4];
    uint32_t r;
    int32_t len;

    FIELD(int32_t, buf, 0) = c;
    FIELD(int32_t, out, 0) = 0;

    if (GAME_VAR(int32_t, ADDR(Locale_CtypeId)) == 0) {
        if (c >= 0x41 && c <= 0x5a)
            c += 0x20;
        return c;
    }

    if (c < 0x100) {
        if (Locale_MaxCharBytes > 1) {
            r = CALL(Char_GetTypeMask, c, 1);
        } else {
            r = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & 1;
        }
        if (r == 0)
            return c;
    }

    if (GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(((uint32_t)(c >> 8)) & 0xff) * 2 + 1] & 0x80) {
        buf[2] = 0;
        buf[0] = (uint8_t)(c >> 8);
        buf[1] = (uint8_t)c;
        len = 2;
    } else {
        buf[1] = 0;
        buf[0] = (uint8_t)c;
        len = 1;
    }

    r = CALL(Crt_MapLocaleString, Locale_CtypeId, 0x100, buf, len, out, 3, 0, 1);
    if (r == 0)
        return c;
    if (r == 1)
        return (int32_t)out[0];
    return (int32_t)(((uint32_t)out[1] << 8) | out[0]);
}
