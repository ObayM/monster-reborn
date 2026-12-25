#include "../decomp.h"

/* reads an optionally signed decimal integer into *out; 0 on success, -1 when skipping space hit the end */
GAME_FN(0x5605a0, CDECLCALL, int32_t, Parse_Int, (char **pp, int32_t *out)) {
    if (CALL(Parse_SkipSpace, pp) != 0)
        return -1;

    int32_t sign = 1;
    *out = 0;
    if (**pp == '+' || **pp == '-') {
        if (**pp == '-') sign = -1;
        ++*pp;
    }

    int32_t ok = 1;
    while (**pp >= '0' && **pp <= '9') {
        ok = 0;
        *out = *out * 10 + (**pp - '0');
        ++*pp;
    }

    *out = *out * sign;
    return ok;
}
