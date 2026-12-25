#include "../decomp.h"

GAME_FN(0x5605a0, CDECLCALL, int32_t, Parse_Int, (char **pp, int32_t *out)) {
    int32_t sign;
    int32_t ret;
    if (CALL(Parse_SkipSpace, pp) != 0) {
        return -1;
    }
    sign = 1;
    *out = 0;
    {
        char c = **pp;
        if (c == '+' || c == '-') {
            if (c == '-') sign = -1;
            *pp = *pp + 1;
        }
    }
    ret = 1;
    while (**pp >= '0') {
        char c = **pp;
        if (c > '9') break;
        ret = 0;
        *out = (int32_t)c + *out * 10 - 0x30;
        *pp = *pp + 1;
    }
    *out = *out * sign;
    return ret;
}
