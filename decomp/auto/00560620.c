#include "../decomp.h"

/* reads a "#rrggbb" color into *out as its red-blue-swapped game value; 0 on success, 3 on a syntax error */
GAME_FN(0x560620, CDECLCALL, int32_t, Parse_QuotedColor, (char **pp, uint32_t *out)) {
    if (CALL(Parse_SkipSpace, pp) != 0)
        return -1;
    if (**pp != '"')
        return 3;
    ++*pp;
    if (**pp != '#')
        return 3;
    ++*pp;

    uint32_t value = 0;
    uint32_t ok = 1;
    for (;;) {
        signed char c = (signed char)**pp;
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
            break;
        ok = 0;
        if (c >= '0' && c <= '9') {
            value = (value << 4) + (c - '0');
        } else {
            value = (value << 4) + ((int32_t)CALL(Crt_ToUpper, (int32_t)c) - '7');
        }
        ++*pp;
    }

    if (**pp != '"')
        return 3;
    ++*pp;

    *out = ((value >> 16) & 0xff) + ((value & 0xff) << 16) + (value & 0xff00);
    return (int32_t)ok;
}
