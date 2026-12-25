#include "../decomp.h"

/* parses a quoted hex color string like "#RRGGBB" and stores it as a byte-swapped (BGR) value */
GAME_FN(0x560620, CDECLCALL, int32_t, ParseQuotedHexColor_560620, (char **pp, uint32_t *out)) {
    uint32_t v;
    uint32_t ret;
    if (CALL(SkipSpace_5604d0, pp) != 0) {
        return -1;
    }
    if (**pp != '"') {
        return 3;
    }
    *pp = *pp + 1;
    if (**pp != '#') {
        return 3;
    }
    *pp = *pp + 1;
    v = 0;
    ret = 1;
    for (;;) {
        signed char c = (signed char)**pp;
        if (!((c >= 0x30 && c <= 0x39) || (c >= 0x61 && c <= 0x66) || (c >= 0x41 && c <= 0x46))) {
            break;
        }
        ret = 0;
        if (c >= 0x30 && c <= 0x39) {
            v = (v << 4) + (uint32_t)((int32_t)c - 0x30);
            *pp = *pp + 1;
        } else {
            int32_t r = (int32_t)CALL(toupper_5c517f, (int32_t)c);
            v = (v << 4) + (uint32_t)(r - 0x37);
            *pp = *pp + 1;
        }
    }
    if (**pp != '"') {
        return 3;
    }
    *pp = *pp + 1;
    *out = ((v >> 16) & 0xff) + ((v & 0xff) << 16) + (v & 0xff00);
    return (int32_t)ret;
}
