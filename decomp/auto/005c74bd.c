#include "../decomp.h"

/* scanf's text to float or double */
GAME_FN(0x5c74bd, CDECLCALL, void, Crt_FloatAssign, (int is_double, uint32_t *to, const char *text)) {
    uint32_t bits[2];
    if (is_double) {
        CALL(ExtFloat_ValueToDouble, bits, text);
        to[0] = bits[0];
        to[1] = bits[1];
    } else {
        CALL(ExtFloat_ValueToFloat, bits, text);
        to[0] = bits[0];
    }
}
