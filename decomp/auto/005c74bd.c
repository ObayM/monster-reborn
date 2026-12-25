#include "../decomp.h"

/* scanf's text to float or double */
GAME_FN(0x5c74bd, CDECLCALL, void, Crt_FloatAssign, (int is_double, uint32_t *to, const char *text)) {
    uint32_t value[2];
    if (is_double) {
        CALL(ExtFloat_ValueToDouble, value, text);
        to[0] = value[0];
        to[1] = value[1];
    } else {
        CALL(ExtFloat_ValueToFloat, value, text);
        to[0] = value[0];
    }
}
