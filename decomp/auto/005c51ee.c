#include "../decomp.h"

/* CRT toupper-style: locale-aware uppercase conversion of a char (handles double-byte chars) */
GAME_FN(0x5c51ee, CDECLCALL, uint32_t, Crt_ToUpperLocale, (uint32_t c)) {
    int32_t ch = (int32_t)c;
    uint32_t arg = c;
    uint32_t out;
    uint32_t r;
    int32_t len;
    uint8_t *ctype;
    uint8_t *ap = (uint8_t *)&arg;
    uint8_t lead;

    if (GAME_VAR(int32_t, ADDR(Locale_CtypeId)) == 0) {
        if (ch >= 0x61 && ch <= 0x7a)
            return (uint32_t)(ch - 0x20);
        return c;
    }

    if (ch < 0x100) {
        if (Locale_MaxCharBytes > 1) {
            r = CALL(Char_GetTypeMask, ch, 2);
        } else {
            ctype = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
            r = (uint32_t)ctype[(int32_t)(ch * 2)] & 2;
        }
        if (r == 0)
            return (uint32_t)ch;
    }

    ctype = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
    lead = (uint8_t)(ch >> 8);
    if (ctype[(uint32_t)lead * 2 + 1] & 0x80) {
        ap[2] = 0;
        ap[0] = lead;
        ap[1] = (uint8_t)ch;
        len = 2;
    } else {
        ap[1] = 0;
        ap[0] = (uint8_t)ch;
        len = 1;
    }

    r = CALL(Crt_MapLocaleString, Locale_CtypeId, 0x200, &arg, len, &out, 3, 0, 1);
    if (r == 0)
        return (uint32_t)ch;
    if (r == 1)
        return out & 0xff;
    return ((out >> 8) & 0xff) << 8 | (out & 0xff);
}
